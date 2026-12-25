/*
 * year1.c - Ghidra Wizard School, Year 1: five first puzzles for Ghidra.
 *
 * SPOILERS! This file holds every answer. Solve the puzzles in Ghidra first,
 * then come back and put this next to what Ghidra showed you.
 *
 * Usage: ./build/year1        (-h for help)
 * Author: DFIR-life. Licence: MIT. Version: see VERSION in common.h.
 *
 * Puzzle numbers stay at 9 or below on purpose: Ghidra may show bigger numbers
 * in hex, and hex is a Year 2 lesson.
 */
#define _POSIX_C_SOURCE 200809L
#include "common.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

enum { HAT, PLATFORM, MAP, FAT_LADY, WANDS };

/* These are not static, so that their names are easy to find in Ghidra. */
int trunk_number;
int owl_number;
int cat_number;
const char *wand_wood;
const char *wand_core;

/* ---------- 1. The Sorting Hat: look in Defined Strings ---------- */

/** Returns the house for a secret word, or -1 if the hat does not know the word. */
int secret_word_house(const char *word) {
    if (strcmp(word, "lionheart") == 0) return 0;
    if (strcmp(word, "badgerpaw") == 0) return 1;
    if (strcmp(word, "eaglefeather") == 0) return 2;
    if (strcmp(word, "serpentscale") == 0) return 3;
    return -1;
}

void sorting_hat(void) {
    char answer[LINE_SIZE];
    int first_time = record.house < 0;
    int pick = first_time ? rand() % HOUSE_COUNT : record.house;

    printf("\nThe Sorting Hat drops over your eyes.\n");
    printf("\"I pick a house by luck. But I also know four secret words.\n");
    printf(" Say one, and YOU choose the house!\"\n");
    for (;;) {
        if (first_time) {
            printf("\n\"Hmm... %s!\"\n", house_names[pick]);
            ask("Is that your house? (y, n, or a secret word) ", answer);
        } else {
            ask("Secret word? (or press Enter to leave) ", answer);
        }
        int secret = secret_word_house(answer);
        if (secret >= 0) {
            record.house = secret;
            printf("\"You found my secret! %s it is!\"\n", house_names[secret]);
            save_record();
            award_points(HAT);
            return;
        }
        if (!first_time) {
            printf(answer[0] ? "\"I do not know that word.\"\n" : "\"Come back soon.\"\n");
            return;
        }
        if (strcmp(answer, "y") == 0 || strcmp(answer, "yes") == 0) {
            record.house = pick;
            save_record();
            printf("\"Welcome to %s!\"\n", house_names[pick]);
            return;
        }
        if (strcmp(answer, "n") == 0 || strcmp(answer, "no") == 0) {
            pick = (pick + 1 + rand() % (HOUSE_COUNT - 1)) % HOUSE_COUNT;
        } else {
            printf("\"I do not know that word.\"\n");
        }
    }
}

/* ---------- 2. Platform 9 3/4: find main ---------- */

void platform_nine_and_three_quarters(void) {
    printf("\nThe platform is hidden, just like the start of a program.\n");
    printf("Every program starts at a function called main.\n");
    printf("Find main. What numbers are on your trunk, your owl and your cat?\n");
    int trunk = ask_number("Trunk number? ");
    int owl = ask_number("Owl number? ");
    int cat = ask_number("Cat number? ");
    if (trunk == trunk_number && owl == owl_number && cat == cat_number) {
        printf("You run at the wall... and WHOOSH! You are on the platform!\n");
        award_points(PLATFORM);
    } else {
        printf("Bonk! That is a real wall. Have another look at main.\n");
    }
}

/* ---------- 3. The Marauder's Map: use the Function Graph ---------- */

/** Walk three steps. Returns 1 if they lead to the secret passage. */
int secret_passage(int step1, int step2, int step3) {
    if (step1 == 2) {
        puts("You tiptoe past a sleeping cat.");
        if (step2 == 1) {
            puts("A suit of armour waves at you.");
            if (step3 == 3) {
                puts("You found the secret passage!");
                return 1;
            }
            puts("Dead end: a broom cupboard.");
        } else {
            puts("Dead end: a grumpy ghost.");
        }
    } else {
        puts("Dead end: the stairs moved!");
    }
    return 0;
}

void marauders_map(void) {
    printf("\nThe map shows a secret passage, three steps away.\n");
    printf("Look at the function secret_passage as a graph.\n");
    printf("1 = left   2 = right   3 = straight on\n");
    int step1 = ask_number("Step 1? ");
    int step2 = ask_number("Step 2? ");
    int step3 = ask_number("Step 3? ");
    if (secret_passage(step1, step2, step3)) {
        award_points(MAP);
    }
}

/* ---------- 4. The Fat Lady: read an if ---------- */

void fat_lady(void) {
    printf("\nThe Fat Lady guards the common room door.\n");
    printf("\"No password, no entry! Turn my two dials.\"\n");
    int first_dial = ask_number("First dial (0 to 9)? ");
    int second_dial = ask_number("Second dial (0 to 9)? ");
    if (first_dial == 7 && second_dial == 4) {
        printf("\"Correct!\" The door swings open.\n");
        award_points(FAT_LADY);
    } else {
        printf("\"Wrong! Have you tried reading my if?\"\n");
    }
}

/* ---------- 5. Ollivander's Wands: rename the functions ---------- */

void mystery_a(void) {
    wand_wood = "oak";
    wand_core = "phoenix feather";
}

void mystery_b(void) {
    wand_wood = "holly";
    wand_core = "unicorn hair";
}

void mystery_c(void) {
    wand_wood = "willow";
    wand_core = "dragon heartstring";
}

void mystery_d(void) {
    wand_wood = "holly";
    wand_core = "phoenix feather";
}

void mystery_e(void) {
    wand_wood = "willow";
    wand_core = "unicorn hair";
}

void ollivanders_wands(void) {
    char box[LINE_SIZE];
    printf("\nOh no! The labels fell off five wand boxes: a, b, c, d and e.\n");
    printf("Look at mystery_a to mystery_e, and give each one a better name.\n");
    printf("Your wand is made of HOLLY, with a PHOENIX FEATHER inside.\n");
    ask("Which box is it? ", box);
    wand_wood = "";
    wand_core = "";
    if (strcmp(box, "a") == 0) mystery_a();
    if (strcmp(box, "b") == 0) mystery_b();
    if (strcmp(box, "c") == 0) mystery_c();
    if (strcmp(box, "d") == 0) mystery_d();
    if (strcmp(box, "e") == 0) mystery_e();
    if (strcmp(wand_wood, "holly") == 0 && strcmp(wand_core, "phoenix feather") == 0) {
        printf("Golden sparks fly! The wand has chosen you.\n");
        award_points(WANDS);
    } else {
        printf("Crash! There goes a vase. Not that one.\n");
    }
}

/* ---------- 6. The feast ---------- */

void end_of_year_feast(void) {
    /* The Year 2 word is scrambled so that Defined Strings does not give it away. */
    static const unsigned char scrambled[] = {0x66, 0x7f, 0x67, 0x65, 0x79};
    int all = PUZZLE_COUNT * POINTS_PER_PUZZLE;
    if (house_points() < all) {
        printf("\nThe Great Hall is still locked. You need %d more points.\n", all - house_points());
        return;
    }
    printf("\n%s", house_colour());
    printf("          *   .   *\n");
    printf("       +=============+\n");
    printf("    /==|             |==\\\n");
    printf("    |  |     GWS     |  |\n");
    printf("    \\==|             |==/\n");
    printf("        \\           /\n");
    printf("         \\_________/\n");
    printf("             | |\n");
    printf("         [=========]\n");
    printf("   %s WINS THE HOUSE CUP!%s\n\n", house_names[record.house], colour_off());
    printf("You finished Year 1 with %d points.\n", house_points());
    printf("Write this down. It opens Year 2: ");
    for (size_t i = 0; i < sizeof scrambled; i++) {
        putchar(scrambled[i] ^ 0x2a);
    }
    printf("\n");
}

/* ---------- The menu ---------- */

void show_menu(void) {
    static const char *const names[PUZZLE_COUNT] = {"The Sorting Hat", "Platform 9 3/4", "The Marauder's Map",
                                                    "The Fat Lady", "Ollivander's Wands"};
    printf("\n%s=== WIZARD SCHOOL, YEAR 1 ===   %s: %d points%s\n", house_colour(), house_names[record.house],
           house_points(), colour_off());
    for (int i = 0; i < PUZZLE_COUNT; i++) {
        printf(" %d. %-20s [%s]\n", i + 1, names[i], record.solved[i] ? "solved" : "      ");
    }
    printf(" 6. %-20s [%s]\n", "End of year feast",
           house_points() == PUZZLE_COUNT * POINTS_PER_PUZZLE ? " open " : "locked");
    printf(" q. Quit\n");
}

int play(void) {
    char choice[LINE_SIZE];
    load_record();
    if (record.house < 0) {
        printf("Welcome to Wizard School!\n");
        sorting_hat();
    }
    for (;;) {
        show_menu();
        ask("Pick one: ", choice);
        if (strcmp(choice, "1") == 0) sorting_hat();
        else if (strcmp(choice, "2") == 0) platform_nine_and_three_quarters();
        else if (strcmp(choice, "3") == 0) marauders_map();
        else if (strcmp(choice, "4") == 0) fat_lady();
        else if (strcmp(choice, "5") == 0) ollivanders_wands();
        else if (strcmp(choice, "6") == 0) end_of_year_feast();
        else if (strcmp(choice, "q") == 0) {
            printf("Your points are safe. Goodbye!\n");
            return 0;
        } else printf("Pick a number from 1 to 6, or q.\n");
    }
}

/** Handle the command line, then play. Returns the exit code. */
int start_school(int argc, char **argv) {
    srand((unsigned)time(NULL) ^ (unsigned)getpid());
    if (argc == 1) return play();
    if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        printf("Ghidra Wizard School, Year 1: five first puzzles for Ghidra.\n\n"
               "Usage: year1 [option]\n"
               "  (no option)    play\n"
               "  --reset        forget your house and points (asks first)\n"
               "  -V, --version  show the version\n"
               "  -h, --help     show this help\n\n"
               "Examples:\n  ./build/year1\n  ./build/year1 --reset\n");
        return 0;
    }
    if (argc == 2 && (strcmp(argv[1], "-V") == 0 || strcmp(argv[1], "--version") == 0)) {
        printf("year1 %s\n", VERSION);
        return 0;
    }
    if (argc == 2 && strcmp(argv[1], "--reset") == 0) return reset_record();
    fprintf(stderr, "[-] I do not know the option '%s'. Try --help.\n", argv[1]);
    return 2;
}

/* main is kept tiny because reading it is puzzle 2. */
int main(int argc, char **argv) {
    trunk_number = 6;
    owl_number = 2;
    cat_number = 8;
    return start_school(argc, argv);
}
