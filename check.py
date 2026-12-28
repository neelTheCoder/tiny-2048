"""Check that player.py, explained.py, and the fast C++ twin choose the same moves.

    g++ -O3 -march=native -pthread search/twin.cpp -o twin && python check.py ./twin
"""
import os, pathlib, random, subprocess, sys
from evaluate import load
from explained import best_move
from game import as_dict, legal, move, spawn

player = load(pathlib.Path(__file__).parent / "player.py")
boards = []
for g in range(12):  # boards from real games, from the first move to the last
    rng = random.Random(f"check-{g}")
    b = spawn(spawn([0] * 16, rng), rng)
    while legal(b) and max(b) < 2048:
        boards.append(b)
        b = spawn(move(b, player(as_dict(b)))[0], rng)
boards = random.Random(0).sample(boards, 3000)
ours = [player(as_dict(b)) for b in boards]
print("explained.py differs on", sum(best_move(as_dict(b)) != m for b, m in zip(boards[:500], ours)), "of 500 boards")
if len(sys.argv) > 1:
    text = "\n".join("%x" % sum((x.bit_length() - 1) << 4 * i for i, x in enumerate(b) if x) for b in boards)
    out = subprocess.run([sys.argv[1], *"2 3 0 1 P 2 1".split()], input=text, text=True, capture_output=True, env={**os.environ, "POS": "1"})
    twin = [(1, -1, 5, -5)[int(x)] for x in out.stdout.split()]
    print("twin differs on", sum(a != b for a, b in zip(ours, twin)), "of", len(twin), "boards")
