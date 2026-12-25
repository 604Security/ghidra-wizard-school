/*
 * common.h - shared parts of Ghidra Wizard School: reading input, houses, points, saving.
 * Used by every year. Author: DFIR-life. Licence: MIT.
 */
#ifndef WIZARD_COMMON_H
#define WIZARD_COMMON_H

#define VERSION "0.1.0"
#define HOUSE_COUNT 4
#define PUZZLE_COUNT 5
#define POINTS_PER_PUZZLE 10
#define LINE_SIZE 64

/** Everything the game remembers. house is -1 until the hat has chosen. */
struct school_record {
    int house;
    int solved[PUZZLE_COUNT];
};

extern struct school_record record;
extern const char *const house_names[HOUSE_COUNT];

/** Show a prompt and read one line in lower case, without outer spaces. Ends the game at end of input. */
void ask(const char *prompt, char answer[LINE_SIZE]);

/** Ask for one whole number. Returns -1 if the answer was not a number from 0 to 9999. */
int ask_number(const char *prompt);

/** Text colour for the current house, or "" when colour is off. */
const char *house_colour(void);
/** Code that turns colour off again, or "" when colour is off. */
const char *colour_off(void);

/** Mark a puzzle (0 to 4) as solved, add its points once, and save. */
void award_points(int puzzle);
/** Points earned so far. */
int house_points(void);

/** Load the saved game. A damaged file is set aside and a new game starts. */
void load_record(void);
/** Save the game. Prints a warning if that fails. */
void save_record(void);
/** Ask, then delete the saved game. Returns a process exit code. */
int reset_record(void);

#endif
