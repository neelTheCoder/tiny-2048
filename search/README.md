# How the player was found

Python is too slow to compare hundreds of designs, so the search ran in C++.

- `first_sweep.cpp`: which way of judging a board is worth the bytes
- `linear_sweep.cpp`: position weights, viewpoints, and wrong-on-purpose sliding rules
- `twin.cpp`: a copy of the final player, used for the big runs. `../check.py` confirms that it picks the same moves as `player.py`.

```
g++ -O3 -march=native -pthread search/twin.cpp -o twin
STOP=11 ./twin 2 3 0 1 P 2 10000 20281228
```

The arguments are lookahead, slide passes, divisor (0 means average), whether to add up scores along the way, weight type (`P` is position to a power), the power, games, and seed. `STOP=11` ends a game at the 2048 tile (2 to the 11th). `EXACT=1` uses the real merging rule in the lookahead, and `OV=1` overwrites every square instead of only empty ones.

`playouts.cpp` tests a random-playout player for comparison: `./playouts 100 15 600 20281228`.

`TAB` sets the lookahead by the number of empty squares, from 0 to 16. `TAB=33322211100000000` is `player_249.py`.

Practice runs used seeds 1, 7, 9, 31, 32, and 777. The seeds behind the published numbers were first used after the player was committed.

## The 355-byte player

`strong.cpp` was used to find it and to play its 5,000 games:

```
g++ -O3 -march=native -pthread search/strong.cpp -o strong
P4=1 PW=.2 WP=1 PE=2 MN=99 PATH=0 LIM=1500 ./strong 44433322211100000 5000 20281230
```

The first argument is the lookahead by number of empty squares. `PW` is the share of 4s it expects, `PE` the power on position, `MN` the weight on tiles rising in order, and `LIM` a time limit in seconds. Practice seeds were 41 to 51.

## The 340-byte player

`budget.cpp` was used to find it and to play its 10,000 games. Seeds were 20281300 to 20281309, 1,000 games each:

```
g++ -O3 -march=native -pthread search/budget.cpp -o budget
P4=1 PW=.2 WP=1 PE=2 MN=99 QB=1000 LIM=99999 ./budget 33322211100000000 1000 20281300
```

`QB` is the thinking budget. Practice seeds were 60 to 82.

By this point ordinary games were lost too rarely to learn from, so versions were compared on `near_lost.txt`: 285 boards taken 12 to 60 moves before a loss in practice games. Add `CR=search/near_lost.txt` to measure how often a version dies within 100 moves of them. The share that died, with boards searched per move:

| Version | Died | Boards per move |
|---|---|---|
| Even lookahead, up to 4 rounds (table 33322...) | 14.1% | 2,093 |
| Even lookahead, up to 5 rounds (table 44332...) | 10.9% | 9,541 |
| Even lookahead, up to 6 rounds (table 55332...) | 8.2% | 74,841 |
| Budget 100 | 10.9% | 1,471 |
| Budget 300 | 8.1% | 6,610 |
| Budget 1,000 | 5.5% | 33,629 |

## Trying to go shorter

`shrink.cpp` was used to test two shorter players that failed on unseen games:

```
g++ -O3 -march=native -pthread search/shrink.cpp -o shrink
WP=1 PE=2 MN=0 WN=1 MT=4 P2=.5 QB=9 TH=.01 LIM=99999 ./shrink 33322211100000000 1000 20281310     # 309 bytes, lost 1 of 1,000
WP=1 PE=2 MN=150 WN=99 MT=0 P2=.5 QB=9 TH=.006 LIM=99999 ./shrink 33322211100000000 1000 20281321  # 327 bytes, lost 1 of 1,000 here, 0 of 1,000 on 20281320
```

`MT` picks a shorter way of judging boards, and `TH` is where the budget runs out. Practice seeds were 90 to 112.

## Playing past 2048

To play until the game is lost, change `while(top(b)<11){H.push_back(b)` to `while(top(b)<15){H.push_back(b)` in `budget.cpp`, then run the 340-byte settings above with 200 games and seed 20281400.

## The second 10,000 games

`second_run.cpp` was written separately, from the 336-byte rewrite. `./second_run 1000 20281500` plays one batch, with seeds up to 20281509. `./second_run 1000 20281509 826` prints the one lost game, a step and a board per line. Boards are 16 hex digits, one per square from the bottom right to the top left, each a power of 2.
