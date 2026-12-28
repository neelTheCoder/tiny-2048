# tiny-2048

A 2048 player in 213 bytes of Python. It reaches the 2048 tile in about 9 out of 10 games.

```python
def f(b,d=2,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=((c!=b)*sum(p*p*c[p]or d and f(c|{p:2},d-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d>1]
```

No imports, no training, no stored weights.

| Test, on games it had never seen | Games | Reached 2048 |
|---|---|---|
| `player.py` itself | 400 | 91.0% (95% interval 87.8% to 93.4%) |
| A C++ copy that picks the same moves | 10,000 | 90.5% (95% interval 89.9% to 91.1%) |

It's the smallest reliable 2048 player I could find, which isn't the same as a world record. [SURVEY.md](SURVEY.md) lists what already existed and where I couldn't look. If you can beat it, please do.

## Try it

You need Python 3.9 or later.

```
python watch.py                  # watch one game in the terminal
python evaluate.py --games 20    # play 20 games and count the wins
```

Each move takes about 20 thousandths of a second.

## What the 213 bytes do

They choose the moves, and nothing else. They hold their own picture of how tiles slide, the search, and the judging of boards. The game itself lives in [game.py](game.py) and isn't counted. Neither is Python.

The board goes in as a dict of position to tile, 0 for empty, in order. Positions are counted on a grid 5 wide:

```
 1  2  3  4
 6  7  8  9
11 12 13 14
16 17 18 19
```

The answer is a step on that grid: `-1` left, `1` right, `-5` up, `5` down. An illegal move raises an error. There are no undos or retries.

## How it works

1. **Try all four moves.** For each one, push every tile along, one square at a time.
2. **Judge the board.** Each tile scores its value times its position squared, so big tiles belong at the bottom right.
3. **Look ahead.** Put a 2 on each empty square in turn, find the best reply, and average. Do that two rounds deep.

[explained.py](explained.py) is the same player written out with readable names.

The gap in the grid saves the most code. Stepping off the edge lands on 5, 10, or another number that isn't on the board, so one line handles all four directions.

**It has the rules slightly wrong.** In the player's head, a tile that has just merged can merge again in the same move. The real rule takes more code, and it didn't help: with the real rule in the lookahead it won 86.7% of 5,000 games.

## What each byte buys

All on unseen games, from [results/ladder.csv](results/ladder.csv):

| Player | Bytes | Reached 2048 |
|---|---|---|
| **This one** | **213** | **90.5%** |
| Position instead of position squared | 211 | 89.1% |
| One slide pass instead of three, position to the 4th power | 209 | 79.7% |
| A 2 dropped on every square, even full ones | 193 | 74.3% |
| Looking ahead one round instead of two | 213 | 78.3% |
| Adding up the replies instead of averaging them | | 8.0% |
| No looking ahead | | 0.0% |

## How it was tested

About 500 designs were compared on practice games. The player was then committed, and only after that were the final games run. Their seeds are in [results/final_python.csv](results/final_python.csv), so anyone can replay them:

```
python evaluate.py --games 400 --tag final
```

[search/](search) holds the C++ used for the search, and [check.py](check.py) confirms that the copy and `player.py` agree on 3,000 boards from real games.

## More

- [SURVEY.md](SURVEY.md): existing 2048 players, from tiny to strongest
- [RELATED.md](RELATED.md): other famous problems squeezed into tiny programs, and which of their tricks worked here

Inspired by Miles Cranmer's 154-byte digit reader. Built with Claude.
