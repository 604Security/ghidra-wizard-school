# Ghidra Wizard School

> **Security notice:** the security of this project has not been assessed. It has had no
> security review, audit or penetration test. Use it at your own risk, and do not rely on it
> where security matters.

A first taste of reverse engineering for a parent and child, with a wizard school theme.
You play a small game. When it asks for something you cannot know, you open the game itself in
[Ghidra](https://github.com/NationalSecurityAgency/ghidra) and find the answer inside. Neither of you needs
to know Ghidra, or how to program.

Year 1 has five puzzles. Each one teaches one thing:

| Puzzle | What you learn |
|--------|----------------|
| 1. The Sorting Hat | Find the words hidden in a program |
| 2. Platform 9 3/4 | Find main, where a program starts |
| 3. The Marauder's Map | See a function as a map of choices |
| 4. The Fat Lady | Read an if |
| 5. Ollivander's Wands | Give things better names |

Every puzzle earns 10 house points, wrong guesses cost nothing, and all five open the end of year feast.

## Play

You need 64-bit Linux (glibc 2.34 or newer, such as Ubuntu 22.04) and Ghidra.

```bash
git clone https://github.com/604Security/ghidra-wizard-school.git
cd ghidra-wizard-school
./game/year1
```

![The game: the Sorting Hat picks a house, then the menu shows five puzzles](docs/images/game-year1.png)

Then print the [spellbook](docs/spellbook-year1.html) (open it in a browser), and open `game/year1` in Ghidra.
[docs/setup.md](docs/setup.md) covers installing everything.

![The cover page of the printable spellbook](docs/images/spellbook-year1.png)

The hat picks your house by luck, and you can say yes or no. To choose for yourself, find its secret words.
Points are saved in `~/.local/share/ghidra-wizard-school/`. Start again with `./game/year1 --reset`.

**Spoilers:** `src/`, `tests/` and `spoilers/` contain the answers. After solving a puzzle, it is fun to put the
real code in `src/year1.c` next to what Ghidra showed you.

## Play with Claude (optional)

With [Claude Code](https://claude.com/claude-code) and the
[GhidraMCP](https://github.com/LaurieWired/GhidraMCP) plugin, Claude can see what you have open in Ghidra.

- `/wizard-setup` helps the parent get everything working.
- `/professor` gives one small hint at a time, and can rename things when you ask. It is told never to give
  the answer, but it is an AI and can slip.

## Build it yourself

`game/year1` is ready to run. If you would rather not run a program someone else built, make your own with gcc,
make and Python 3:

```bash
make            # builds build/year1
make test       # checks it
make release    # tests, then refreshes game/year1
```

## Next

Year 2 will add hex numbers, loops and switches. Keep the word from the feast: it opens Year 2.

## Credits

An unofficial fan project, made for learning. It is not affiliated with, or endorsed by, J.K. Rowling,
Warner Bros. or the Ghidra project. It contains no images or text from the books or films. Code: [MIT](LICENSE).
