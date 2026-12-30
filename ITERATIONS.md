# Ten iterations, from first try to best

Each of these is a complete player you can run, in [iterations/](iterations). They're in the order of the idea, which is also roughly weakest to strongest. About 500 designs were compared for the 213-byte player and roughly 150 more after it. These are the ten that taught the most, plus two that went too far.

| # | What changed | Bytes | Reached 2048 | Games were |
|---|---|---|---|---|
| [1](#1-look-one-round-ahead) | Look one round ahead | 213 | 78.3% of 5,000 | unseen |
| [2](#2-slide-only-once) | Slide only once | 210 | 79.7% of 5,000 | unseen |
| [3](#3-score-by-plain-position) | Score by plain position | 211 | 89.1% of 5,000 | unseen |
| [4](#4-the-smallest-reliable-one) | The smallest reliable one | 213 | 90.5% of 10,000 | unseen |
| [5](#5-look-further-only-when-crowded) | Look further only when crowded | 249 | 93.2% of 20,000 | unseen |
| [6](#6-look-three-rounds-ahead-always) | Look three rounds ahead, always | 213 | 94.5% of 5,000 | unseen |
| [7](#7-drop-the-rule-about-order) | Drop the rule about order | 286 | 98.8% of 1,135 | practice |
| [8](#8-reward-order-and-expect-4s) | Reward order, and expect 4s | 355 | 99.9% of 5,000 | unseen |
| [9](#9-spend-a-budget-on-likely-futures) | Spend a budget on likely futures | 340 | 100% of 10,000 | unseen |
| [10](#10-say-the-same-thing-in-fewer-bytes) | Say the same thing in fewer bytes | 337 | 100% of 10,000 (played by number 9) | unseen |

"Unseen" games were first played after the design was fixed. "Practice" games were used to choose between designs, so they flatter a little. The games were played by C++ copies. Each copy picked the same moves as the Python file on every board compared.

To run one: `python evaluate.py --player iterations/05_faster_249.py --games 20`. Add `--cache` for numbers 5 and 7 to 10.

## 1. Look one round ahead

**213 bytes. Reached 2048 in 78.3% of 5,000 unseen games.** Code: [iterations/01_one_round_213.py](iterations/01_one_round_213.py). Reference: [results/ladder.csv](results/ladder.csv).

```python
def f(b,d=1,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=((c!=b)*sum(p*p*c[p]or d and f(c|{p:2},d-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d>0]
```

**What it does.** Try each move, drop a 2 on every empty square, find the best reply, and average. A board is scored by each tile times its position squared, so big tiles belong at the bottom right.

**What it taught.** Without any lookahead, the same scoring won 0 of its test games. Imagining a single tile is what makes it work at all.

## 2. Slide only once

**210 bytes. Reached 2048 in 79.7% of 5,000 unseen games.** Code: [iterations/02_one_slide_210.py](iterations/02_one_slide_210.py). Reference: [results/ladder.csv](results/ladder.csv).

```python
def f(b,d=2,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for p in b:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=((c!=b)*sum(p**4*c[p]or d and f(c|{p:2},d-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d>1]
```

**What it does.** Two rounds of lookahead, but tiles are only pushed one square instead of all the way, and position counts to the 4th power.

**What it taught.** The slide can be badly wrong and still be useful. It saves 3 bytes over the next good one and costs 11 points, so it wasn't worth it.

## 3. Score by plain position

**211 bytes. Reached 2048 in 89.1% of 5,000 unseen games.** Code: [iterations/03_plain_position_211.py](iterations/03_plain_position_211.py). Reference: [results/ladder.csv](results/ladder.csv).

```python
def f(b,d=2,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=((c!=b)*sum(p*c[p]or d and f(c|{p:2},d-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d>1]
```

**What it does.** The full slide, and each tile times its position, not squared.

**What it taught.** Squaring the position costs 2 bytes and buys 1.4 points.

## 4. The smallest reliable one

**213 bytes. Reached 2048 in 90.5% of 10,000 unseen games.** Code: [iterations/04_smallest_213.py](iterations/04_smallest_213.py). Reference: [player.py](player.py).

```python
def f(b,d=2,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=((c!=b)*sum(p*p*c[p]or d and f(c|{p:2},d-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d>1]
```

**What it does.** Two rounds of lookahead with position squared. Its picture of the rules is slightly wrong: a tile that just merged can merge again.

**What it taught.** The wrong rule is shorter, and here it won more than the real rule did (86.7%).

## 5. Look further only when crowded

**249 bytes. Reached 2048 in 93.2% of 20,000 unseen games.** Code: [iterations/05_faster_249.py](iterations/05_faster_249.py). Reference: [player_249.py](player_249.py).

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

**What it does.** The number of empty squares sets the lookahead: up to three rounds on a crowded board, almost none on an open one.

**What it taught.** Games are lost on crowded boards, so that's where thinking pays. It wins more and takes less than half the time.

## 6. Look three rounds ahead, always

**213 bytes. Reached 2048 in 94.5% of 5,000 unseen games.** Code: [iterations/06_two_to_three_rounds_213.py](iterations/06_two_to_three_rounds_213.py). Reference: [results/ladder.csv](results/ladder.csv).

```python
def f(b,d=3,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for p in[*b]*3:
   if c.get(p+D)in(0,c[p]):c[p+D]+=c[p];c[p]=0
  v+=((c!=b)*sum(p*p*c[p]or d and f(c|{p:2},d-1)/str(c).count(' 0')for p in c),D),
 return max(v)[d>2]
```

**What it does.** The 213-byte player with a 3 in place of a 2.

**What it taught.** Brute force works, but each move takes about 20 times longer, and it still loses 1 game in 18.

## 7. Drop the rule about order

**286 bytes. Reached 2048 in 98.8% of 1,135 practice games.** Code: [iterations/07_no_order_rule_286.py](iterations/07_no_order_rule_286.py). Reference: [search/shrink.cpp](search/shrink.cpp).

```python
def f(b,d=2e2,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::-D//9|1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  v+=(c!=b!=(q:=d/5/str(c).count(' 0'))and sum(c[p]<1 and f(c|{p:2},4*q)+f(c|{p:4},q)if q>1 else d*p*p*c[p]for p in c),D),
 return max(v)[d>199]
```

**What it does.** A later experiment: the search from number 9, scored only by position squared.

**What it taught.** It looked as good as the full version on near-lost boards, but it lost more full games. Tiles need a reward for rising in order, not just for sitting in the corner. This one was dropped.

## 8. Reward order, and expect 4s

**355 bytes. Reached 2048 in 99.9% of 5,000 unseen games.** Code: [iterations/08_even_lookahead_355.py](iterations/08_even_lookahead_355.py). Reference: [player_355.py](player_355.py).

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

**What it does.** The real merging rule, 4s as well as 2s, up to four rounds of lookahead, and extra points when neighbors rise in order toward the corner.

**What it taught.** The reward for order helped the most. It lost 5 games of 5,000.

## 9. Spend a budget on likely futures

**340 bytes. Reached 2048 in 100% of 10,000 unseen games.** Code: [iterations/09_budget_340.py](iterations/09_budget_340.py). Reference: [player_340.py](player_340.py).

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

**What it does.** Every move gets a budget, divided at each step among the squares where a tile could land. When a path's share runs out, it's scored.

**What it taught.** This was the breakthrough. On near-lost boards it survived more often than even lookahead with about a sixth of the work, and it took fewer bytes.

## 10. Say the same thing in fewer bytes

**337 bytes. Reached 2048 in 100% of 10,000 unseen games, played by number 9.** Code: [iterations/10_same_moves_337.py](iterations/10_same_moves_337.py). Reference: [player_337.py](player_337.py).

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

**What it does.** The same solver as number 9, making the same moves. Instead of dividing a budget down from 1,000, it multiplies a count up from 1, which makes three of its numbers shorter.

**What it taught.** Changing only how it's written keeps the result. The 10,000 games were played by number 9. This one picked the same move on all 341 boards compared, and the cutoff was checked for every value it can reach.

## Two cuts that went too far

Both change how it plays, not just how it is written, and both lost a game they had never seen.

**309 bytes: lost 1 of 1,000.** It merges the three rules for judging a board into one: position squared times the smallest of a tile and its right and lower neighbors. In fast practice games that lost about three times as often. It also treats 2s and 4s as equally likely. Code: [iterations/too_far_309.py](iterations/too_far_309.py).

```python
def f(b,d=9,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::-D//9|1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  v+=(c!=b and sum(c[p]<1 and f(c|{p:2},q)+f(c|{p:4},q)if(q:=d/2/str(c).count(' 0'))>.01 else d*p*p*min(c.get(p+i,9e9)for i in(0,1,5))for p in c),D),
 return max(v)[d>8]
```

**327 bytes: lost 1 of 2,000.** It puts back the way number 9 judges boards, but still treats 2s and 4s as equally likely. Code: [iterations/too_far_327.py](iterations/too_far_327.py).

```python
def f(b,d=9,*v):
 for D in-5,-1,1,5:
  c=b|{}
  for i in 0,0,1,0:
   for p in[*b][::-D//9|1]:
    if c.get(p+D)==i*c[p]:c[p+D]+=c[p];c[p]=0
  v+=(c!=b and sum(c[p]<1 and f(c|{p:2},q)+f(c|{p:4},q)if(q:=d/2/str(c).count(' 0'))>.006 else d*sum(p*p*c[p]/300+min(c[p],c.get(p+i,9e9))for i in(1,5))for p in c),D),
 return max(v)[d>8]
```

## A later loss

A second 10,000 games, with new seeds, had one loss. Numbers 9 and 10 make the same moves, so their record together is 19,999 of 20,000. The lost game is in [results/lost_game.txt](results/lost_game.txt).

## Everything else

- [results/ladder.csv](results/ladder.csv): scores of the versions tested on unseen games
- [search/](search): the C++ used to try the rest, with the settings for each
- [SURVEY.md](SURVEY.md): other people's solvers
- [RELATED.md](RELATED.md): where the ideas came from
