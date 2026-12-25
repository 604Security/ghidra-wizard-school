# Year 1 answers, for the parent

> **Security notice:** the security of this project has not been assessed. It has had no
> security review, audit or penetration test. Use it at your own risk, and do not rely on it
> where security matters.

SPOILERS below.

| Puzzle | Answer |
|--------|--------|
| 1. Sorting Hat | lionheart (Gryffindor), badgerpaw (Hufflepuff), eaglefeather (Ravenclaw), serpentscale (Slytherin) |
| 2. Platform 9 3/4 | trunk 6, owl 2, cat 8 |
| 3. Marauder's Map | 2, 1, 3 (right, left, straight on) |
| 4. Fat Lady | 7, then 4 |
| 5. Ollivander's Wands | d |
| 6. Feast | LUMOS (keep it for Year 2) |

## How each one works

1. Window, Defined Strings. The four words sit together, just above the hat's own sentences. The list starts with
   dull names such as fgets and strcmp: those are borrowed tools that every program uses. Any one word solves it.
   To see which word gives which house, open secret_word_house: 0 is Gryffindor, 1 Hufflepuff, 2 Ravenclaw,
   3 Slytherin.
2. In the Symbol Tree open Functions and click main. The Decompiler shows trunk_number = 6, owl_number = 2 and
   cat_number = 8.
3. Click secret_passage, then Window, Function Graph. Each box ends in a question, and the lines show where each
   answer leads. CMP means compare, and JNZ means "jump if they are not the same". So the right number is the one
   that does not jump. The Decompiler shows the same thing as three ifs, one inside another.
4. Click fat_lady. The Decompiler shows if ((iVar1 == 7) && (iVar2 == 4)). Ghidra made up the names iVar1 and
   iVar2: they are the first and second dial. && means "and", and == means "is the same as".
5. mystery_a is oak and phoenix feather, b is holly and unicorn hair, c is willow and dragon heartstring,
   d is holly and phoenix feather, e is willow and unicorn hair. To rename one, click its name and press L.

## Things worth saying out loud

- "The game had to know the answer to check it, so the answer had to be inside."
- "Ghidra did not have our code. It worked this out from the program."
- Afterwards, open `src/year1.c` and find the same function. What did Ghidra get right? Which names did it lose?
