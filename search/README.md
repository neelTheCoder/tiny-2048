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
