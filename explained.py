"""player.py written out in full. Same moves, readable names."""


def best_move(board, depth=2, top=True):
    options = []
    for step in (-5, -1, 1, 5):  # up, left, right, down
        after = dict(board)
        # Slide: push every tile one square at a time, three passes over the board.
        # Squares off the edge aren't in the dict, so .get() returns None there.
        # This is not quite the real rule: here a merged tile may merge again.
        for _ in range(3):
            for p in board:
                if after.get(p + step) in (0, after[p]):
                    after[p + step] += after[p]
                    after[p] = 0
        value = 0  # a move that changes nothing is worth nothing
        if after != board:
            empty = [p for p in after if after[p] == 0]
            # Big tiles belong on high-numbered squares, at the bottom right.
            value = sum(p * p * tile for p, tile in after.items())
            if depth:
                # Add the average result of a 2 landing on each empty square.
                for p in empty:
                    value += best_move({**after, p: 2}, depth - 1, False) / len(empty)
        options.append((value, step))
    value, step = max(options)
    return step if top else value
