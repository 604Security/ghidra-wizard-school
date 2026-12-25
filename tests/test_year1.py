"""Tests for Year 1. SPOILERS: contains every answer. Run with: make test"""

import os
import re
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GAME = ROOT / os.environ.get("GAME", "build/year1")
SECRET_WORDS = {
    "lionheart": "Gryffindor",
    "badgerpaw": "Hufflepuff",
    "eaglefeather": "Ravenclaw",
    "serpentscale": "Slytherin",
}
SOLVE_2_TO_5 = ["2", "6", "2", "8", "3", "2", "1", "3", "4", "7", "4", "5", "d"]


class Year1Test(unittest.TestCase):
    def setUp(self) -> None:
        self._tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self._tmp.cleanup)
        self.save = Path(self._tmp.name) / "ghidra-wizard-school" / "save.txt"

    def play(self, *lines: str, args: tuple[str, ...] = (), code: int = 0) -> str:
        """Run the game with typed lines, check its exit code, return its output."""
        result = subprocess.run(
            [str(GAME), *args], input="".join(f"{line}\n" for line in lines), text=True,
            capture_output=True, timeout=10, env={**os.environ, "XDG_DATA_HOME": self._tmp.name},
        )
        self.assertEqual(result.returncode, code, result.stdout + result.stderr)
        return result.stdout + result.stderr

    def test_full_game_and_reload(self) -> None:
        out = self.play("lionheart", *SOLVE_2_TO_5, "6", "q")
        self.assertEqual(out.count("*** 10 points to Gryffindor"), 5)
        self.assertIn("WINS THE HOUSE CUP", out)
        self.assertIn("opens Year 2: LUMOS", out)
        self.assertIn("Gryffindor: 50 points", self.play("q"))

    def test_every_secret_word_picks_its_house(self) -> None:
        for word, house in SECRET_WORDS.items():
            with self.subTest(word=word):
                self.save.unlink(missing_ok=True)
                self.assertIn(f"{house}: 10 points", self.play(f"  {word.upper()} ", "q"))

    def test_random_house_yes_and_no(self) -> None:
        out = self.play("n", "n", "banana", "y", "q")
        offers = re.findall(r'"Hmm\.\.\. (\w+)!"', out)
        self.assertEqual(len(offers), 4)
        self.assertNotEqual(offers[0], offers[1])
        self.assertNotEqual(offers[1], offers[2])
        self.assertEqual(offers[2], offers[3])
        self.assertIn(f"{offers[3]}: 0 points", out)
        later = self.play("1", "badgerpaw", "q")
        self.assertIn("Hufflepuff: 10 points", later)

    def test_wrong_answers_cost_nothing(self) -> None:
        out = self.play("lionheart", "2", "1", "x", "", "3", "1", "1", "1", "4", "4", "7", "5", "b", "5", "z", "6", "9", "q")
        self.assertEqual(out.count("*** 10 points"), 1)
        self.assertIn("still locked. You need 40 more", out)
        self.assertIn("Gryffindor: 10 points", self.play("q"))

    def test_points_are_given_once(self) -> None:
        out = self.play("lionheart", "4", "7", "4", "4", "7", "4", "q")
        self.assertIn("already have the points", out)
        self.assertIn("Gryffindor: 20 points", out)

    def test_overlong_input_is_one_answer(self) -> None:
        out = self.play("lionheart", "A" * 100_000, "q")
        self.assertEqual(out.count("Pick a number from 1 to 6"), 1)

    def test_end_of_input_is_a_clean_goodbye(self) -> None:
        self.assertIn("Goodbye", self.play())
        self.assertFalse(self.save.exists())

    def test_damaged_saves_are_set_aside(self) -> None:
        self.play("lionheart", "q")
        good = self.save.read_text()
        for bad in ("", "junk", good.replace("house 0", "house 99"), good.replace("year1 1", "year1 7"), good + "x"):
            with self.subTest(bad=bad):
                self.save.write_text(bad)
                self.assertIn("looks jinxed", self.play("y", "q"))
                self.assertEqual(self.save.with_name("save.txt.bad").read_text(), bad)

    def test_reset_asks_first(self) -> None:
        self.play("lionheart", "q")
        self.play("n", args=("--reset",))
        self.assertTrue(self.save.exists())
        self.play("y", args=("--reset",))
        self.assertFalse(self.save.exists())

    def test_options(self) -> None:
        self.assertIn("Examples", self.play(args=("--help",)))
        self.assertRegex(self.play(args=("--version",)), r"^year1 \d+\.\d+\.\d+")
        self.assertIn("[-]", self.play(args=("--nope",), code=2))

    def test_program_does_not_leak(self) -> None:
        data = GAME.read_bytes()
        for word in SECRET_WORDS:
            self.assertIn(word.encode(), data)
        self.assertNotIn(b"lumos", data.lower())
        self.assertNotIn(str(ROOT).encode(), data)
        self.assertNotIn(str(Path.home()).encode() + b"/", data)


if __name__ == "__main__":
    unittest.main()
