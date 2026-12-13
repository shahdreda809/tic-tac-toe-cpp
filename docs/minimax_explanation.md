# Minimax Algorithm

## 1. Overview

Minimax is a decision-making algorithm for two-player games where players take turns. The computer tries every possible move, imagines how the game would continue if both players play perfectly, and picks the move that leads to the best result for itself.

In this project it is used by `MinimaxStrategy` (the **Hard** difficulty). Because Tic-Tac-Toe is small, the algorithm searches the whole game tree, so the computer never loses.

## 2. The Two Roles

| Role | Who | Goal |
|---|---|---|
| **Maximizing** | The computer | Choose the move with the **highest** score |
| **Minimizing** | The opponent, as imagined by the computer | Choose the move with the **lowest** score, because it is the worst outcome for the computer |

## 3. Scoring

| Result at the end of a game | Score |
|---|---|
| Computer wins | `10 - depth` |
| Draw | `0` |
| Opponent wins | `depth - 10` |

`depth` is the number of moves played since the search started. Subtracting it makes the computer prefer a **fast win** over a slow one, and a **slow loss** over a fast one.

## 4. How It Works

1. If the game is over (someone won, or the board is full), return the score.
2. Otherwise, try every empty cell: place a mark on a **copy** of the board, then call `minimax` again for the other player.
3. If it is the computer's turn, keep the **maximum** score. If it is the opponent's turn, keep the **minimum** score.
4. At the top level, the computer plays the cell with the highest score.

### Pseudocode

```
function minimax(board, isMaximizing, depth):
    if computer has won:  return 10 - depth
    if opponent has won:  return depth - 10
    if board is full:     return 0

    if isMaximizing:
        best = -infinity
        for each empty cell:
            play the computer's mark in that cell (on a copy)
            best = max(best, minimax(copy, false, depth + 1))
        return best
    else:
        best = +infinity
        for each empty cell:
            play the opponent's mark in that cell (on a copy)
            best = min(best, minimax(copy, true, depth + 1))
        return best
```

## 5. Worked Examples

Rows and columns start from 0.

### Example 1: Winning move

```
 X |   |
---+---+---
 O | O |
---+---+---
   |   | X
```

It is `O`'s turn. Playing row 1, column 2 completes the middle row, so the search returns `10 - 1 = 9`. This is the highest possible score, so the computer chooses this move.

### Example 2: Blocking

```
 X | X |
---+---+---
   |   |
---+---+---
   |   | O
```

It is `O`'s turn. If `O` plays anywhere except row 0, column 2, then `X` wins on the next move, which gives `2 - 10 = -8`. Blocking at row 0, column 2 avoids that score, so it is the better move and the computer chooses it.

## 6. Implementation in the Project

| Part | What it does |
|---|---|
| `chooseMove(board, symbol)` | Tries every empty cell, calls `minimax` for each one, and returns the cell with the highest score |
| `minimax(board, symbol, isMaximizing, depth)` | The recursive function described above |

Files: `include/MinimaxStrategy.h` and `src/MinimaxStrategy.cpp`.

Instead of undoing a move after trying it, the code passes a **copy** of the board (`Board temp = board;`), so the real board is never modified during the search.

## 7. Complexity

From an empty board there are at most about 550,000 positions to examine (255,168 possible complete games). This is small for a computer, so no optimization is needed. For larger games, **alpha-beta pruning** can skip branches that cannot change the result.

## 8. Tests

`tests/test_strategies.cpp` verifies that:

- Minimax takes a winning move.
- Minimax blocks the opponent's winning move.
- Minimax never loses to the random strategy (40 games, as first and as second player).
- Minimax against Minimax always ends in a draw.