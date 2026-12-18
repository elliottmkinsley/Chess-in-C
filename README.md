# Chess in C

I wrote a chess rules engine in C in 2024 and built a Python board to play it with a friend on one computer. The C program decides where a piece can move. Pygame draws the board and sends clicks back to the engine.

[Watch the original walkthrough](https://www.youtube.com/watch?v=c5EpBuiD3CU) · [Part two](https://www.youtube.com/watch?v=AzvSEgOATyM) · [Project notes](https://github.com/elliottmkinsley/elliottmkinsley/tree/main/projects/chess)

<img src="board.png" width="400" alt="The white knight on g1 is selected. The engine highlights e2, f3 and h3 after both players advance their e-pawns.">

## Play locally

Use Python 3.11 to 3.13 and a C11 compiler. Run these commands from the repository folder. On Windows, the example uses GCC from MinGW and the Python launcher.

**Windows**

```powershell
gcc -std=c11 -Wall -Wextra main.c chessUtility.c pieceUtility.c -o chess.exe
py -3.13 -m pip install -r requirements.txt
py -3.13 main.py
```

**macOS or Linux**

```sh
cc -std=c11 -Wall -Wextra main.c chessUtility.c pieceUtility.c -o chess
python3 -m venv .venv
.venv/bin/python -m pip install -r requirements.txt
.venv/bin/python main.py
```

White moves first. Click a piece to see its legal destinations, then click a highlighted square. Clicking elsewhere clears the selection. To castle, move the king two squares toward the rook. Press Esc to close the game.

## How the two programs talk

I wanted the board to show exactly the moves the engine would accept. For example, a knight pinned against its king should have no moves to highlight. The engine tries a move on a copy of the board and checks whether the king would be exposed.

[Python](SubProcess.py) launches the [C process](main.c) and sends each click as a row and column. The engine returns three grids of eight rows each, followed by a game status. A Python reader thread puts the lines in a queue for the [Pygame interface](main.py).

| Grid | What the board reads |
| --- | --- |
| Pieces | The piece on each square. G means knight and X means empty. |
| Sides | P for White, O for Black and X for empty. |
| Highlights | A 1 marks a legal destination for the selected piece. |

The status is 0 during play, 1 for checkmate and 2 for stalemate.

## Tests

After compiling, run `py -3.13 -m unittest -v` on Windows or `.venv/bin/python -m unittest -v` on macOS or Linux. The [tests](test_chess.py) play moves through the compiled engine, including a pin, castling, Fool's Mate and a stalemate on White's tenth turn. A headless Pygame test clicks through an opening move.

## Scope and history

This is an updated edition of my solo project. I used AI assistance to prepare this release, including changes to move validation, protocol handling, the new pieces drawn with Pygame primitives and regression tests. The videos show the earlier version.

Pawns automatically promote to queens. En passant, underpromotion and draws by repetition or the fifty-move rule are outside this version. Both players make their own moves.
