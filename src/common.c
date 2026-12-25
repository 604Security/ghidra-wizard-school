/*
 * common.c - shared parts of Ghidra Wizard School: reading input, houses, points, saving.
 * Author: DFIR-life. Licence: MIT. Version: see VERSION in common.h.
 */
#define _POSIX_C_SOURCE 200809L
#include "common.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define PATH_SIZE 4096
#define SAVE_HEADER "ghidra-wizard-school 1"

struct school_record record = {.house = -1};
const char *const house_names[HOUSE_COUNT] = {"Gryffindor", "Hufflepuff", "Ravenclaw", "Slytherin"};

static int colour_is_on(void) {
    return isatty(STDOUT_FILENO) && getenv("NO_COLOR") == NULL;
}

const char *house_colour(void) {
    static const char *const colours[HOUSE_COUNT] = {"\033[1;31m", "\033[1;33m", "\033[1;34m", "\033[1;32m"};
    return colour_is_on() && record.house >= 0 ? colours[record.house] : "";
}

const char *colour_off(void) {
    return colour_is_on() ? "\033[0m" : "";
}

void ask(const char *prompt, char answer[LINE_SIZE]) {
    printf("%s", prompt);
    fflush(stdout);
    if (fgets(answer, LINE_SIZE, stdin) == NULL) {
        printf("\nGoodbye!\n");
        exit(0);
    }
    if (strchr(answer, '\n') == NULL) {
        /* Throw away the rest of a very long line so it is not read as the next answer. */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    size_t start = strspn(answer, " \t\r\n");
    size_t length = strlen(answer + start);
    while (length > 0 && isspace((unsigned char)answer[start + length - 1])) {
        length--;
    }
    memmove(answer, answer + start, length);
    answer[length] = '\0';
    for (size_t i = 0; i < length; i++) {
        answer[i] = (char)tolower((unsigned char)answer[i]);
    }
}

int ask_number(const char *prompt) {
    char answer[LINE_SIZE];
    ask(prompt, answer);
    size_t length = strlen(answer);
    if (length == 0 || length > 4 || strspn(answer, "0123456789") != length) {
        return -1;
    }
    return atoi(answer);
}

int house_points(void) {
    int points = 0;
    for (int i = 0; i < PUZZLE_COUNT; i++) {
        points += record.solved[i] ? POINTS_PER_PUZZLE : 0;
    }
    return points;
}

void award_points(int puzzle) {
    if (record.solved[puzzle]) {
        printf("You already have the points for this one. Still great magic!\n");
        return;
    }
    record.solved[puzzle] = 1;
    save_record();
    printf("%s*** %d points to %s! ***%s\n", house_colour(), POINTS_PER_PUZZLE, house_names[record.house],
           colour_off());
}

/* Fill in the save file's path, making its folders if asked. Returns 0 if that is not possible. */
static int save_path(char path[PATH_SIZE], int make_folders) {
    const char *data = getenv("XDG_DATA_HOME");
    const char *home = getenv("HOME");
    int n;
    if (data != NULL && data[0] == '/') {
        n = snprintf(path, PATH_SIZE, "%s/ghidra-wizard-school/save.txt", data);
    } else if (home != NULL && home[0] == '/') {
        n = snprintf(path, PATH_SIZE, "%s/.local/share/ghidra-wizard-school/save.txt", home);
    } else {
        return 0;
    }
    if (n < 0 || n >= PATH_SIZE - 8) { /* room for ".new" and ".bad" */
        return 0;
    }
    for (char *slash = strchr(path + 1, '/'); make_folders && slash != NULL; slash = strchr(slash + 1, '/')) {
        *slash = '\0';
        int failed = mkdir(path, 0700) != 0 && errno != EEXIST;
        *slash = '/';
        if (failed) {
            return 0;
        }
    }
    return 1;
}

void save_record(void) {
    char path[PATH_SIZE], temporary[PATH_SIZE + 8];
    int ok = 0;
    if (save_path(path, 1)) {
        snprintf(temporary, sizeof temporary, "%s.new", path);
        FILE *file = fopen(temporary, "w");
        if (file != NULL) {
            ok = fprintf(file, "%s\nhouse %d\nyear1 %d %d %d %d %d\n", SAVE_HEADER, record.house, record.solved[0],
                         record.solved[1], record.solved[2], record.solved[3], record.solved[4]) > 0;
            ok = fclose(file) == 0 && ok;
            ok = ok && rename(temporary, path) == 0;
        }
    }
    if (!ok) {
        printf("(Sorry, I could not save your points.)\n");
    }
}

/* Read a save file into *r. Returns 1 only if every part of it makes sense. */
static int parse_record(FILE *file, struct school_record *r) {
    char header[LINE_SIZE], extra;
    if (fgets(header, sizeof header, file) == NULL || strcmp(header, SAVE_HEADER "\n") != 0) {
        return 0;
    }
    int *s = r->solved;
    if (fscanf(file, "house %d year1 %d %d %d %d %d", &r->house, &s[0], &s[1], &s[2], &s[3], &s[4]) != 6 ||
        fscanf(file, " %c", &extra) == 1 || r->house < 0 || r->house >= HOUSE_COUNT) {
        return 0;
    }
    for (int i = 0; i < PUZZLE_COUNT; i++) {
        if (s[i] != 0 && s[i] != 1) {
            return 0;
        }
    }
    return 1;
}

void load_record(void) {
    char path[PATH_SIZE], damaged[PATH_SIZE + 8];
    struct school_record loaded;
    if (!save_path(path, 0)) {
        return;
    }
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return;
    }
    int ok = parse_record(file, &loaded);
    fclose(file);
    if (ok) {
        record = loaded;
        return;
    }
    snprintf(damaged, sizeof damaged, "%s.bad", path);
    printf("Your saved game looks jinxed, so we will start a new one.\n");
    if (rename(path, damaged) == 0) {
        printf("(The old file is kept as save.txt.bad)\n");
    }
}

int reset_record(void) {
    char path[PATH_SIZE], answer[LINE_SIZE];
    ask("Forget your house and all your points? (y/n) ", answer);
    if (strcmp(answer, "y") != 0 && strcmp(answer, "yes") != 0) {
        printf("Nothing was changed.\n");
        return 0;
    }
    if (!save_path(path, 0) || (unlink(path) != 0 && errno != ENOENT)) {
        printf("Sorry, I could not remove the saved game.\n");
        return 1;
    }
    printf("Obliviate! You have a fresh start.\n");
    return 0;
}
