# What already existed

Searched December 28, 2026, before any building. The question: has anyone published a tiny program that reliably reaches the 2048 tile?

**I didn't find one.** The strong players are large. The small players don't win. That is "none that I could find", not proof that none exists: X posts can't be searched from here, most READMEs in the GitHub list were not opened, and Code Golf Stack Exchange was only readable through a mirror.

## Where I looked

- **GitHub:** 23 repository searches, giving 1,767 repositories. Filtering names and descriptions for AI words left the list in [survey/github_repos.csv](survey/github_repos.csv). It is a keyword filter, so expect some strays and some misses. Code search was also tried for very small files, without a useful hit.
- **Forums, papers, blogs, and gists:** the pages linked below.

## Small code

| Player | Size | Result | Source |
|---|---|---|---|
| "Wipers", JavaScript | 454 bytes | best score 12,156 in an hour, most runs 3,000 to 7,000 | [Code Golf challenge](https://codegolf.stackexchange.com/questions/25226/2048-bot-challenge) ([mirror](https://qastack.fr/codegolf/25226/2048-bot-challenge)) |
| "GreedyBot", JavaScript | 536 bytes minified | 6,080 to 7,532 | same |
| David Mulder's bot, JavaScript | 345 bytes | 7,668, but run faster than the rules allow | same |
| "Bottomstacker", JavaScript | not stated | best valid score 9,912 on the scoreboard | same |
| HackerRank contest bot, Python 2 | about 260 lines | no win rate given | [gist](https://gist.github.com/pebbie/9834698) |
| Random-playout function Neel found online, Python | 640 bytes, plus a `step()` function that isn't included | 35.5% reach 2048 (600 games, measured here with [search/playouts.cpp](search/playouts.cpp)) | source unknown |
| 2048 *game*, no player | 491 bytes | not a player | [list of golfed JavaScript](https://gist.github.com/xem/206db44adbdd09bac424) |
| 2048 *game*, no player | 1,995 characters | not a player | [JS1k 2014](https://js1k.com/2014-dragons/details/1824) |

A game that reaches the 2048 tile scores roughly 18,000 or more, so the Code Golf scores above are from games that did not get there. Those bots had a harder job in one way: their bytes also cover driving the web page.

One building block does have a golfed record: merging a single row takes [61 bytes of Python](https://qastack.fr/codegolf/95409/2048-like-array-shift) (by xnor). A player needs that in four directions, plus a search and a way to judge boards.

## Simple strategies, any size

| Strategy | Reaches 2048 | Games | Source |
|---|---|---|---|
| Random, corner rule, or snake weights with no lookahead | 0% | 2,000 each | [codelong888](https://dev.to/codelong888/i-let-bots-play-2048-the-corner-rule-never-won-but-imagining-one-random-tile-did-1e3j) |
| Snake weights, imagining 12 random tiles | 59.2% | 500 | same |
| Random playouts, 100 per move | 80% | not stated | [ronzil](https://github.com/ronzil/2048-AI) |
| Minimax with hand-made rules | about 90% | not stated | [Stack Overflow, archived](https://tinmarino.com/stackoverflow_html/Algorithm_top_100.html) |
| Minimax, 4 deep | 71% | 100 | [Nie, Hou, and An, Stanford CS229](https://cs229.stanford.edu/proj2016/report/NieHouAn-AIPlays2048-report.pdf) |
| Expectimax with snake weights, 4 deep, best version | 64% | 100 | same |
| Reinforcement learning on three board features | 0.7% | 100 | same |
| Expectimax, 2 to 8 deep | 79% | 100 | [NwobiaDavid](https://github.com/NwobiaDavid/2048-Algorithm-Comparison) |
| Random playouts, 25 to 50 per move | 15% | 100 | same |
| Evolved neural network | 0% | 100 | same |
| Best entry in a MATLAB contest | over 70% | 1,000 | [MathWorks](https://blogs.mathworks.com/pick/2014/05/02/2048-algorithms/?from=en) |
| Expectimax, 4 to 7 deep, three-part board score | 92.8% | 250 | [LK Forge](https://lkforge.com/games/2048/blog-how-the-ai-solver-works) |
| Language model evolving its own scoring code | 5.3% | see paper | [arXiv 2510.20205](https://arxiv.org/html/2510.20205v1) |

## Size against win rate

Of eight repositories opened to measure their code, these had both a published win rate and a clear main file.

| Player | Main player file | Reaches 2048 |
|---|---|---|
| [nneonneo](https://github.com/nneonneo/2048-ai) | 15,746 bytes, C++ | [all 1,000 games](https://www.randalolson.com/2015/04/27/artificial-intelligence-has-crushed-all-human-records-in-2048-heres-how-the-ai-pulled-it-off/) |
| [LK Forge](https://github.com/lucian-devops/2048-ai-solver) | 9,909 bytes, JavaScript | [92.8% of 250 games](https://lkforge.com/games/2048/blog-how-the-ai-solver-works) |
| [ronzil](https://github.com/ronzil/2048-AI) | 2,206 bytes plus its game code, JavaScript | 80% |
| `player_340.py` here | 340 bytes, Python | 100% of 10,000 games |
| `player_355.py` here | 355 bytes, Python | 99.9% of 5,000 games |
| `player_249.py` here | 249 bytes, Python | 93.2% of 20,000 games |
| `player.py` here | 213 bytes, Python | 90.5% of 10,000 games |

These are ordinary source files with comments. Their authors weren't trying to be small.

## The strongest players

| Player | Result | What it needs | Source |
|---|---|---|---|
| 2048EndgameTablebase | 32,768 in 86.1%, 65,536 in 8.4% (1,200 games) | 10 GB of disk for basic use | [repo](https://github.com/game-difficulty/2048EndgameTablebase) |
| PufferLib policy | 65,536 in 33.96% after an update | a 15 MB network | [write-up](https://kywch.github.io/blog/2025/12/curriculum-learning-2048-tetris/) |
| macroxue's 2048-ai | 32,768 in 80.5%, 65,536 in 3.5% (1,000 games) | about 27 GB of memory | [repo](https://github.com/macroxue/2048-ai) |
| nneonneo's 2048-ai | 2,048 and 4,096 in all 1,000 games | compiled C++ with lookup tables | [Randal Olson](https://www.randalolson.com/2015/04/27/artificial-intelligence-has-crushed-all-human-records-in-2048-heres-how-the-ai-pulled-it-off/) |
| Multi-stage learning | 32,768 in 31.75% | large weight tables | [arXiv 1606.07374](https://arxiv.org/pdf/1606.07374) |

There is also a video comparing three kinds of player, [I Built an AI that DESTROYS 2048](https://www.youtube.com/watch?v=Dpd7GfsYioA). The video itself couldn't be watched from here. Its numbers come from the author's repository, which matches the shortened link in the description.

These numbers come from each author's own tests, under their own rules and time limits. They are not a like-for-like ranking.

## The random-playout function, checked

For each legal move it plays 100 short random games of up to 15 moves and picks the move with the most points. The snippet leaves out `step()`, so the test used the real 2048 rules, with a new tile after every move. If `step()` adds no new tiles, it reaches 2048 in 1.3% of 300 games. Letting the random games run to the end is stronger: ronzil reports 80% above.
