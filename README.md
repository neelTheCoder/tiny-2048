# tiny-2048

A 2048 player in 213 bytes of Python. It reaches the 2048 tile in about 9 out of 10 games. A slower one in [340 bytes](#one-that-won-all-10000-games-in-340-bytes) won all 10,000 of its test games.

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

## A stronger one in 249 bytes

```python
def f(b,d=0,*v):
 e=d or 4-str(b).count(' 0')//3
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=(c!=b and sum(p*p*c[p]or 1<e and f(c|{p:2},e-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d<1]
```

It wins more and takes less than half the time per move. When the board is nearly empty there's little to work out, so it looks one round ahead or less. When the board is crowded it looks three rounds ahead.

| Player | Bytes | Reached 2048 | Games | Time per move |
|---|---|---|---|---|
| `player.py` | 213 | 90.5% | 10,000 | about 15 ms |
| **`player_249.py`** | **249** | **93.2%** (92.9% to 93.5%) | 20,000 | about 6 ms |
| `player.py` with `d=3` and `d>2` | 213 | 94.5% (93.8% to 95.1%) | 5,000 | about 325 ms |

These games were played by the C++ copy. The Python file itself won 926 of 1,000 unseen games: 92.6% (95% interval 90.8% to 94.1%).

## One that won all 10,000 games, in 340 bytes

```python
def f(b,d=1e3,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::D<0 or-1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  k=str(c).count(' 0');q=d/-~k;v+=(c!=b and sum(c[p]<1 and(4*f(c|{p:2},q)+f(c|{p:4},q/4))/k/5 if q>1 else p*p*c[p]+99*sum(min(c[p],c.get(p+q,9e9))for q in(1,5))for p in c),D),
 return max(v)[d>999]
```

It reached 2048 in **10,000 of 10,000** games it had never seen. The code and the seeds were [committed](https://github.com/neelTheCoder/tiny-2048/commit/0ddb87b) before the first of those games was played. It wins in about 964 moves on average, and no player can average below about 929.

That isn't proof that it can never lose, because the new tiles are random. With no losses in 10,000, the real win rate is very likely (95%) above 99.97%.

What changed from the 355-byte player below is where it spends its thinking. That one looks equally far ahead down every path. This one starts each move with a budget of 1,000 and splits it among the empty squares at every step, with a quarter as much for a 4 as for a 2. When a path's budget runs out, it judges the board and stops. So it looks far ahead when few things can happen, which is when games are lost, and doesn't waste time on unlikely tiles.

The 10,000 games were played by a C++ copy (`search/budget.cpp`) that picked the same move as the Python on all 800 boards compared. The Python file itself has played only 8 full games, and won all of them. It takes about half a second per move with `--cache`, which remembers boards during each move and doesn't change the moves.

## The one before it, in 355 bytes

```python
def f(b,d=0,*v):
 e=d or 5-str(b).count(' 0')//3
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::D<0 or-1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  v+=(c!=b and sum(c[p]<1 and(4*f(c|{p:2},e-1)+f(c|{p:4},e-1))/str(c).count(' 0')if e>1 else p*p*c[p]+99*sum(min(c[p],c.get(p+q,9e9))for q in(1,5))for p in c),D),
 return max(v)[d<1]
```

It reached 2048 in **4,995 of 5,000** unseen games: 99.9% (95% interval 99.77% to 99.96%). It wins in about 969 moves on average, and no player can average below about 929.

No player can promise every game, because the new tiles are random. These changes got it from 93% to 99.9%:

- **It knows the real merging rule**, unlike the smaller two.
- **It expects 4s as well as 2s.** It counts them as 1 in 5, more often than the real 1 in 10. That tested slightly better.
- **It likes tiles that rise in order** toward the bottom right, not just big tiles sitting there. This helped the most.
- **It looks up to four rounds ahead** on crowded boards.

The price is time: about a third of a second per move, even with boards remembered during each move (`--cache`, which doesn't change the moves). The 5,000 games were played by a C++ copy that picked the same move as the Python on all 3,517 boards compared. The Python file itself has played only 8 full games, and won all of them.

## Try it

You need Python 3.9 or later.

```
python watch.py                  # watch one game in the terminal
python evaluate.py --games 20    # play 20 games and count the wins
```

Each move takes about 15 thousandths of a second. Add `--player player_249.py` or `--player player_340.py --cache` to test the stronger ones.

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

About 500 designs were compared on practice games. The player was then committed, and only after that were the final games run. The 249-byte player was found later and tested the same way, on new seeds. All the Python games are listed in [results/](results), so anyone can replay them:

```
python evaluate.py --games 400 --tag final
python evaluate.py --player player_249.py --games 1000 --tag final249
```

[search/](search) holds the C++ used for the search, and [check.py](check.py) confirms that the copy and `player.py` agree on 3,000 boards from real games.

## More

- [SURVEY.md](SURVEY.md): existing 2048 players, from tiny to strongest
- [RELATED.md](RELATED.md): other famous problems squeezed into tiny programs, and which of their tricks worked here

Inspired by Miles Cranmer's 154-byte digit reader. Built with Claude.
