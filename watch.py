"""Watch one game in the terminal:  python watch.py [seed]"""
import sys, time
from evaluate import load
from game import play


def show(board, score, step):
    rows = "\n".join("".join(f"{x or '.':>6}" for x in board[i:i + 4]) for i in range(0, 16, 4))
    print(f"\033[2J\033[Hscore {score}\n\n{rows}\n", flush=True)
    time.sleep(0.02)


top, score, moves = play(load("player.py"), sys.argv[1] if len(sys.argv) > 1 else time.time(), on_move=show)
print(f"top tile {top}, {moves} moves")
