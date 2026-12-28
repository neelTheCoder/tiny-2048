# Similar feats, and what carried over

Other people have squeezed famous problems into tiny programs. This is what they did, and whether it worked here.

| Feat | Size | Result | The trick |
|---|---|---|---|
| [Handwritten digits, Miles Cranmer](https://omnilenscodex.substack.com/p/a-154-byte-program-classifies-9511) | 154 bytes | 95.11% on MNIST | a 57-byte string is raised to powers until it overflows, which makes 570 weights |
| [Handwritten digits, @SolsticeEm73365](https://x.com/SolsticeEm73365) | 147 bytes | 95.26% on MNIST (their figure) | the same recipe, squeezed further |
| [mnist-golf-1000](https://github.com/jphilleo/mnist-golf-1000) | 993 bytes | see repo | a compressed file holding weights and code, taught by a larger model |
| [Robot hand rolling a ball](https://github.com/DavidLXu/revo3-heuristic-learning) | 103 bytes | 5.74 turns in 20 seconds | the overflow trick again, with a 21-byte string for 63 settings |
| [Beating neural nets](https://trinkle23897.github.io/beating-neural-nets/) | from 758 bytes up | CIFAR-100, Atari, Go, and more | an agent edits plain code against a score, no training |
| [BootChess](https://en.chessbase.com/post/the-world-s-smallest-chess-engines) | 487 bytes | plays chess | leaves out castling and en passant |
| [Toledo Nanochess](https://nanochess.org/chess3.html) | 1,326 bytes | plays full chess | one flat board with a border, so edge checks are nearly free |
| [Dellacherie's Tetris player](https://ar5iv.labs.arxiv.org/html/1905.01652) | six features | 660,000 lines on average | a few good features plus lookahead beat early learned players |
| [Atari with six neurons](https://arxiv.org/abs/1806.01363v1) | 6 to 18 neurons | close to much larger networks | splits seeing from deciding |

## What carried over

- **Let the computer search, not the code (chess).** Looking one move deeper costs no bytes. Lookahead does most of the work here.
- **A flat board with a border (Nanochess).** Squares are numbered on a grid 5 wide, so stepping off the edge lands on a number that isn't on the board. One line of code then handles all four directions.
- **Leave rules out (BootChess).** The player's idea of the game is wrong. It thinks a tile can merge again and again in one move, and that every new tile is a 2. Fixing the merging rule did not raise the win rate (see the README).
- **One simple score instead of many (Tetris).** Each tile is worth its value times its position squared. That is the whole judgment.
- **Freeze, then test on unseen data.** The write-up of the 154-byte program couldn't establish which data its search had used. Here the player was committed before the final games were run.

## What didn't

- **Packing weights into a string.** It is the heart of the digit programs, which need hundreds of weights. This player needs 16, and `p*p` already gives good ones for 3 characters. A string plus its decoder would cost more.
- **Learning from a bigger model.** With so few numbers to set, trying them directly was enough.
