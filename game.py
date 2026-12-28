"""The real 2048 rules, kept apart from the player. The player never sees this file.

A board is 16 numbers, row by row, 0 for empty. The player is handed the same
board as a dict {position: tile}, with positions counted on a grid 5 wide:

     1  2  3  4
     6  7  8  9
    11 12 13 14
    16 17 18 19

It answers with a step on that grid: -1 left, 1 right, -5 up, 5 down.
"""
import random

LINES = {
    -1: [[4 * r + c for c in range(4)] for r in range(4)],
    1: [[4 * r + 3 - c for c in range(4)] for r in range(4)],
    -5: [[4 * r + c for r in range(4)] for c in range(4)],
    5: [[4 * (3 - r) + c for r in range(4)] for c in range(4)],
}


def merge(line):
    """Slide one line toward its start. Each tile merges at most once."""
    tiles = [x for x in line if x]
    out, gained = [], 0
    while tiles:
        x = tiles.pop(0)
        if tiles and tiles[0] == x:
            x += tiles.pop(0)
            gained += x
        out.append(x)
    return out + [0] * (4 - len(out)), gained


def move(board, step):
    new, gained = board[:], 0
    for line in LINES[step]:
        cells, g = merge([board[i] for i in line])
        gained += g
        for i, x in zip(line, cells):
            new[i] = x
    return new, gained


def legal(board):
    return [s for s in LINES if move(board, s)[0] != board]


def spawn(board, rng):
    """A 2 (90%) or a 4 (10%) on a random empty square."""
    board = board[:]
    board[rng.choice([i for i, x in enumerate(board) if not x])] = 2 if rng.random() < 0.9 else 4
    return board


def as_dict(board):
    return {5 * (i // 4) + i % 4 + 1: x for i, x in enumerate(board)}


def play(player, seed, stop_at=2048, on_move=None):
    """Play one game. An illegal move raises an error. No undo, no retries."""
    rng = random.Random(seed)
    board, score, moves = spawn(spawn([0] * 16, rng), rng), 0, 0
    while legal(board) and max(board) < stop_at:
        step = player(as_dict(board))
        if step not in legal(board):
            raise ValueError(f"illegal move {step} on {board}")
        slid, gained = move(board, step)
        board, score, moves = spawn(slid, rng), score + gained, moves + 1
        if on_move:
            on_move(board, score, step)
    return max(board), score, moves
