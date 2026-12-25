# Ghidra Wizard School

> **Security notice:** the security of this project has not been assessed. It has had no
> security review, audit or penetration test. Use it at your own risk, and do not rely on it
> where security matters.

A wizard-themed Ghidra course for a parent and a young child. Year 1 is one C program with five puzzles.

- While people are playing, never reveal an answer. `src/`, `tests/` and `spoilers/` hold the answers, and
  `.claude/settings.json` blocks reading them. To work on the game itself, the parent removes those deny lines.
- Player-facing text: short sentences, plain words, for a young reader with a parent beside them.
- After changing `src/`, run `make release`, so that `game/year1` matches the source.
- Puzzle functions keep clear names and are not static, so they are easy to find in Ghidra. Year 1 puzzle numbers
  stay at 9 or below. Check any puzzle change in Ghidra's decompiler.
- Every .md file keeps the security notice near its top.
- No personal details about the players anywhere in the repo.
