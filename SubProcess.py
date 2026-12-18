# SubProcess.py

import subprocess
import threading
import queue
import os
from pathlib import Path

ENGINE = Path(__file__).resolve().with_name("chess.exe" if os.name == "nt" else "chess")

class ChessEngine:
    def __init__(self, executable_path=ENGINE):
        # Start the C subprocess
        self.process = subprocess.Popen(
            [executable_path],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            text=True,
            bufsize=1  # Line-buffered for real-time communication
        )

        # Queue to store output lines
        self.output_queue = queue.Queue()

        # Start a thread to read the subprocess output
        self.output_thread = threading.Thread(target=self._read_output)
        self.output_thread.daemon = True
        self.output_thread.start()

    def _read_output(self):
        for line in self.process.stdout:
            self.output_queue.put(line.strip())
        self.output_queue.put(None)

    def _read_line(self):
        try:
            line = self.output_queue.get(timeout=5)
        except queue.Empty as exc:
            raise RuntimeError("The chess process timed out.") from exc
        if line is None:
            raise RuntimeError("The chess process closed the connection.")
        return line

    def _get_output(self):
        # Every frame has 24 rows and one status line, even at startup.
        rows = [self._read_line().split() for _ in range(24)]
        status = self._read_line()
        if any(len(row) != 8 for row in rows) or status not in ("0", "1", "2"):
            raise RuntimeError("Invalid chess board response.")
        return int(status), rows[:8], rows[8:16], rows[16:]

    def get_initial_board(self):
        return self._get_output()[1:]

    def _send_square(self, row, col):
        if row not in range(8) or col not in range(8):
            raise ValueError("Square outside the board")
        self.process.stdin.write(f"{row} {col}\n")
        self.process.stdin.flush()
        return self._get_output()

    def select_piece(self, row, col):
        return self._send_square(row, col)

    def move_piece(self, end_row, end_col):
        return self._send_square(end_row, end_col)

    def close(self):
        self.process.stdin.close()
        try:
            self.process.wait(timeout=2)
        except subprocess.TimeoutExpired:
            self.process.kill()
            self.process.wait()
        self.output_thread.join()
        self.process.stdout.close()
