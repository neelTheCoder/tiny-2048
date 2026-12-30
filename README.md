# tiny-2048

A 2048 solver in **337 bytes** of Python. It reached the 2048 tile in **19,999 out of 20,000** test games: all of the first 10,000, and 9,999 of a second 10,000.

```python
def f(b,d=1,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::-D//9|1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  k=str(c).count(' 0');q=d*-~k;v+=(c!=b and sum(c[p]<1 and(4*f(c|{p:2},q)+f(c|{p:4},q*4))/k/5 if q<1e3 else p*p*c[p]+99*sum(min(c[p],c.get(p+q,9e9))for q in(1,5))for p in c),D),
 return max(v)[d<2]
```

No imports, no training, no stored weights. It uses expectimax: try every move, imagine the tiles that could land next, and pick the move with the best average outcome.

The first 10,000 were played with [`player_340.py`](player_340.py), a 340-byte version of the same solver. This one is the same search written more briefly, so it makes the same moves: both picked the same move on all 341 boards compared, and the cutoff matches in every case it can reach.

The code and the seeds were [committed](https://github.com/neelTheCoder/tiny-2048/commit/0ddb87b) before the first of those games was played. The second 10,000 used new seeds and a second C++ copy, written from a 336-byte rewrite that someone posted on X and that makes the same moves.

**It can lose.** One game in the second run got stuck at 512 after 469 moves. Replayed in Python, this version picks the same move on all 469 boards, so it loses that game too. Every board is in [results/lost_game.txt](results/lost_game.txt). Over both runs that is 99.995%, and the real win rate is very likely (95%) between 99.97% and 99.999%.

When this was published, it was the smallest solver I could find that wins like this, which isn't the same as a world record. The 336-byte rewrite is now one byte smaller. [SURVEY.md](SURVEY.md) lists what already existed and where I couldn't look. If you can beat it, please do.

## All the players

| Player | Bytes | Reached 2048 | Games | Time per move |
|---|---|---|---|---|
| **[`player_337.py`](player_337.py)** | **337** | **99.995%** (99.97% to 99.999%) | 20,000, played by copies that make the same moves | about 500 ms with `--cache` |
| [`player_340.py`](player_340.py) | 340 | 99.995%, same moves as the 337 | 20,000 | about 500 ms with `--cache` |
| [`player_355.py`](player_355.py) | 355 | 99.9% (99.77% to 99.96%) | 5,000 | about 360 ms with `--cache` |
| [`player_249.py`](player_249.py) | 249 | 93.2% (92.9% to 93.5%) | 20,000 | about 6 ms |
| [`player.py`](player.py) | 213 | 90.5% (89.9% to 91.1%) | 10,000 | about 15 ms |

Brackets are 95% intervals. These games were played by C++ copies that picked the same move as the Python on every board compared. The Python files themselves have played fewer full games: 4 of 4 won for the 337, 8 of 8 for the 340, 8 of 8 for the 355, 926 of 1,000 for the 249, and 364 of 400 for the 213.

The path from the first try to the best, with code and an explanation for each step, is in [ITERATIONS.md](ITERATIONS.md).

## Try it

You need Python 3.9 or later.

```
python evaluate.py --player player_337.py --cache --games 1   # the 337-byte solver, about 8 minutes a game
python evaluate.py --games 20                                 # the 213-byte one, much faster
python watch.py                                               # watch the 213-byte one play in the terminal
```

`--cache` remembers boards already worked out during a move. It saves time and doesn't change the moves.

## How the 337 bytes work

1. **Try all four moves.** For each one, slide the tiles twice, merge equal neighbors once, and slide again. That is the real 2048 rule.
2. **Imagine the next tile.** Put a 2, and then a 4, on every empty square, and find the best reply to each. A 4 counts as 1 in 5, more often than the real 1 in 10, which tested slightly better.
3. **Skip unlikely futures.** Each path keeps a count of how unlikely it is, starting at 1. At every step it is multiplied by the number of empty squares plus one, and by 4 more for a 4. When it reaches 1,000, stop and judge the board. So it skips futures less likely than roughly 1 in 1,000, and looks furthest ahead when the board is almost full, which is when games are lost. (The 340-byte version does the same thing backward, dividing down from 1,000.)
4. **Judge the board.** Each tile scores its value times its position squared, so big tiles belong at the bottom right. Neighbors that rise in order toward that corner score extra.

It wins in about 964 moves on average. No player can average below about 929.

**Past 2048:** left to play until they lost, 200 separate games all reached at least 4,096. The best tile was 16,384 in 49 of them (24.5%), 8,192 in 140, and 4,096 in 11. None reached 32,768. These ran on the C++ copy of the 340-byte version, seed 20281400, and each game is in [results/past_2048.csv](results/past_2048.csv).

## What the bytes cover

They choose the moves, and nothing else. They hold their own picture of how tiles slide, the search, and the judging of boards. The game itself lives in [game.py](game.py) and isn't counted. Neither is Python.

The board goes in as a dict of position to tile, 0 for empty, in order. Positions are counted on a grid 5 wide:

```
 1  2  3  4
 6  7  8  9
11 12 13 14
16 17 18 19
```

The answer is a step on that grid: `-1` left, `1` right, `-5` up, `5` down. An illegal move raises an error. There are no undos or retries.

# The other players

## 355 bytes: wins 99.9%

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

## 249 bytes: wins 93.2%, and the fastest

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

It wins more than the 213-byte player and takes less than half the time per move. When the board is nearly empty there's little to work out, so it looks one round ahead or less. When the board is crowded it looks three rounds ahead.

| Player | Bytes | Reached 2048 | Games | Time per move |
|---|---|---|---|---|
| `player.py` | 213 | 90.5% | 10,000 | about 15 ms |
| **`player_249.py`** | **249** | **93.2%** (92.9% to 93.5%) | 20,000 | about 6 ms |
| `player.py` with `d=3` and `d>2` | 213 | 94.5% (93.8% to 95.1%) | 5,000 | about 325 ms |

These games were played by the C++ copy. The Python file itself won 926 of 1,000 unseen games: 92.6% (95% interval 90.8% to 94.1%).

## 213 bytes: wins 90.5%

```python
def f(b,d=2,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=((c!=b)*sum(p*p*c[p]or d and f(c|{p:2},d-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d>1]
```

1. **Try all four moves.** For each one, push every tile along, one square at a time.
2. **Judge the board.** Each tile scores its value times its position squared, so big tiles belong at the bottom right.
3. **Look ahead.** Put a 2 on each empty square in turn, find the best reply, and average. Do that two rounds deep.

[explained.py](explained.py) is the same player written out with readable names.

The gap in the grid saves the most code. Stepping off the edge lands on 5, 10, or another number that isn't on the board, so one line handles all four directions.

**It has the rules slightly wrong.** In the player's head, a tile that has just merged can merge again in the same move. The real rule takes more code, and it didn't help: with the real rule in the lookahead it won 86.7% of 5,000 games.

### What each of the 213 bytes buys

All on unseen games, from [results/ladder.csv](results/ladder.csv):

| Player | Bytes | Reached 2048 |
|---|---|---|
| **The 213-byte player** | **213** | **90.5%** |
| Position instead of position squared | 211 | 89.1% |
| One slide pass instead of three, position to the 4th power | 210 | 79.7% |
| A 2 dropped on every square, even full ones | 193 | 74.3% |
| Looking ahead one round instead of two | 213 | 78.3% |
| Adding up the replies instead of averaging them | | 8.0% |
| No looking ahead | | 0.0% |

## How it was tested

About 500 designs were compared on practice games to find the 213-byte player, and more for each one after it. Each player was committed before its final games were run, on seeds it had never seen. All the Python games are listed in [results/](results), so anyone can replay them:

```
python evaluate.py --games 400 --tag final
python evaluate.py --player player_249.py --games 1000 --tag final249
```

[search/](search) holds the C++ used for the search, and [check.py](check.py) confirms that the copy and `player.py` agree on 3,000 boards from real games.

## More

- [ITERATIONS.md](ITERATIONS.md): ten versions, from the first try to the best
- [SURVEY.md](SURVEY.md): existing 2048 players, from tiny to strongest
- [RELATED.md](RELATED.md): other famous problems squeezed into tiny programs, and which of their tricks worked here

Inspired by Miles Cranmer's 154-byte digit reader. Built with Claude.
