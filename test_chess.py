"""Run through the same protocol the player uses, against the compiled engine."""

import asyncio
import os
import subprocess
import unittest

from SubProcess import ENGINE, ChessEngine


def square(name):
    return 8 - int(name[1]), ord(name[0]) - ord("a")


class ChessTests(unittest.TestCase):
    def setUp(self):
        self.engine = ChessEngine()
        self.addCleanup(self.engine.close)
        self.start = self.engine.get_initial_board()

    def play(self, *moves):
        for move in moves:
            source, dest = square(move[:2]), square(move[2:])
            _, _, _, highlights = self.engine.select_piece(*source)
            self.assertEqual(highlights[dest[0]][dest[1]], "1", move)
            status, board, sides, cleared = self.engine.move_piece(*dest)
            self.assertTrue(all(value == "0" for row in cleared for value in row))
            self.assertEqual(board[source[0]][source[1]], "X")
        return status, board, sides

    def test_opening(self):
        pieces, sides, _ = self.start
        self.assertEqual("".join(pieces[7]), "RGBQKBGR")
        self.assertEqual(sides[6], ["P"] * 8)
        self.assertEqual(sides[1], ["O"] * 8)
        _, _, _, highlights = self.engine.select_piece(*square("e2"))
        self.assertEqual([(r, c) for r, row in enumerate(highlights)
                          for c, flag in enumerate(row) if flag == "1"],
                         [square("e4"), square("e3")])

    def test_illegal_destination_does_not_consume_turn(self):
        self.engine.select_piece(*square("a2"))
        self.assertEqual(self.engine.move_piece(*square("a8"))[1:], self.start)
        self.play("a2a4", "h7h5")

    def test_capture(self):
        status, board, sides = self.play("e2e4", "d7d5", "e4d5")
        self.assertEqual((status, board[3][3], sides[3][3]), (0, "P", "P"))

    def test_both_sides_castle(self):
        _, board, sides = self.play("e2e4", "e7e5", "g1f3", "g8f6",
                                    "f1c4", "f8c5", "e1g1", "e8g8")
        for row, side in ((7, "P"), (0, "O")):
            self.assertEqual(board[row][4:], ["X", "R", "K", "X"])
            self.assertEqual(sides[row][5:7], [side, side])

    def test_pinned_knight(self):
        self.play("d2d4", "e7e5", "b1c3", "f8b4")
        _, _, _, marks = self.engine.select_piece(*square("c3"))
        self.assertFalse(any("1" in row for row in marks))

    def test_fools_mate(self):
        status, _, _ = self.play("f2f3", "e7e5", "g2g4", "d8h4")
        self.assertEqual(status, 1)

    def test_stalemate(self):
        status, _, _ = self.play("e2e3", "a7a5", "d1h5", "a8a6",
                                 "h5a5", "h7h5", "h2h4", "a6h6",
                                 "a5c7", "f7f6", "c7d7", "e8f7",
                                 "d7b7", "d8d3", "b7b8", "d3h7",
                                 "b8c8", "f7g6", "c8e6")
        self.assertEqual(status, 2)

    def test_bad_coordinates_close_engine(self):
        result = subprocess.run([ENGINE], input="9 0\n", capture_output=True,
                                text=True, timeout=5, check=True)
        self.assertEqual(len(result.stdout.splitlines()), 25)

    def test_headless_board(self):
        os.environ["SDL_VIDEODRIVER"] = "dummy"
        import main
        from main import pygame
        self.addCleanup(pygame.quit)
        for x, y in [(360, 520), (360, 360)]:
            pygame.event.post(pygame.event.Event(pygame.MOUSEBUTTONDOWN,
                                                 button=1, pos=(x, y)))
        pygame.event.post(pygame.event.Event(pygame.QUIT))
        asyncio.run(main.main(*self.start, self.engine))
        _, board, _, _ = self.engine.select_piece(*square("e7"))
        self.assertEqual(board[4][4], "P")
        self.assertEqual(len(main.PIECE_IMAGES), 12)


if __name__ == "__main__":
    unittest.main()
