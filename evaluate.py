"""Run the player itself on seeded games and count how many reach 2048.

    python evaluate.py --games 400 --tag final --out results/final_python.csv
"""
import argparse, csv, math, multiprocessing, pathlib
from game import play

HERE = pathlib.Path(__file__).parent


def load(path, depth=2):
    src = pathlib.Path(path).read_text()
    if depth != 2:
        src = src.replace("d=2", f"d={depth}").replace("d>1", f"d>{depth - 1}")
    space = {}
    exec(src, space)
    return space["f"]


def wilson(wins, n, z=1.96):
    p, d = wins / n, 1 + z * z / n
    mid, half = (p + z * z / 2 / n) / d, z * math.sqrt(p * (1 - p) / n + z * z / 4 / n / n) / d
    return mid - half, mid + half


def job(a):
    path, depth, tag, i, stop = a
    return (f"{tag}-{i}", *play(load(path, depth), f"{tag}-{i}", stop))


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--player", default=HERE / "player.py")
    ap.add_argument("--games", type=int, default=20)
    ap.add_argument("--depth", type=int, default=2)
    ap.add_argument("--tag", default="demo")
    ap.add_argument("--stop-at", type=int, default=2048)
    ap.add_argument("--out")
    o = ap.parse_args()
    jobs = [(o.player, o.depth, o.tag, i, o.stop_at) for i in range(o.games)]
    rows = []
    with multiprocessing.Pool() as pool:
        for r in pool.imap_unordered(job, jobs):
            rows.append(r)
            print(f"{len(rows):4d}  {r[0]:>12}  top tile {r[1]:5d}  {r[3]} moves", flush=True)
    rows.sort(key=lambda r: int(r[0].rsplit("-", 1)[1]))
    if o.out:
        with open(o.out, "w", newline="") as fh:
            w = csv.writer(fh)
            w.writerow(["seed", "top_tile", "score", "moves"])
            w.writerows(rows)
    wins = sum(r[1] >= 2048 for r in rows)
    lo, hi = wilson(wins, len(rows))
    print(f"\nreached 2048 in {wins} of {len(rows)} games: {wins / len(rows):.1%} (95% interval {lo:.1%} to {hi:.1%})")
