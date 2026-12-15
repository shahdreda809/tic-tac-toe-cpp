<h1 align="center">Tic-Tac-Toe (X-O) in C++</h1>

<p align="center">
  A console Tic-Tac-Toe game built with clean object-oriented design,<br>
  featuring three computer difficulty levels, including an unbeatable Minimax opponent.
</p>

<p align="center">
  <img alt="C++11" src="https://img.shields.io/badge/C%2B%2B-11-blue.svg?logo=c%2B%2B">
  <img alt="Tests" src="https://img.shields.io/badge/tests-27%20passing-brightgreen.svg">
  <img alt="Platform" src="https://img.shields.io/badge/platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey.svg">
  <img alt="Course" src="https://img.shields.io/badge/course-Object--Oriented%20Programming-orange.svg">
</p>

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Getting Started](#getting-started)
- [How to Play](#how-to-play)
- [Difficulty Levels](#difficulty-levels)
- [Architecture](#architecture)
- [OOP Concepts](#oop-concepts)
- [Testing](#testing)
- [Project Structure](#project-structure)
- [Documentation](#documentation)
- [Future Improvements](#future-improvements)
- [Author](#author)

---

## Overview

This project was developed for the Object-Oriented Programming course. It applies **encapsulation**, **inheritance**, **polymorphism** and **abstraction**, and uses the **Strategy pattern** so that the computer's difficulty can be changed without modifying the player class.

The game logic is completely separate from the user interface, which makes the core classes easy to test and to reuse with a different front end.

---

## Features

- Two game modes: **Player vs Player** and **Player vs Computer**
- Three difficulty levels: **Easy**, **Medium** and **Hard**
- Choose your symbol (X or O) and decide who moves first
- Score tracking across rounds, with a reset option
- Robust input handling: invalid, out-of-range and already-taken positions are rejected without crashing
- 27 automated checks covering every winning line, draws and all strategies

---

## Getting Started

### Prerequisites

A C++ compiler with C++11 support or newer (`g++` or `clang++`).

### Build

Run from the project root folder.

| Platform | Command |
|---|---|
| Windows (PowerShell / cmd) | `g++ -Iinclude src/main.cpp src/Board.cpp src/Player.cpp src/HumanPlayer.cpp src/ComputerPlayer.cpp src/RandomStrategy.cpp src/MediumStrategy.cpp src/MinimaxStrategy.cpp src/Game.cpp -o game` |
| Linux / macOS | `g++ -Iinclude src/*.cpp -o game` |

### Run

| Platform | Command |
|---|---|
| Windows (PowerShell) | `.\game` |
| Windows (cmd) | `game` |
| Linux / macOS | `./game` |

---

## How to Play

Choose a cell by entering a number from 1 to 9:

```
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

After each round you can start a new round, reset the score, or quit.

<details>
<summary><b>Sample session</b></summary>

```
=== Tic-Tac-Toe ===
1. Player vs Player
2. Player vs Computer
Choose mode: 2
1. Easy
2. Medium
3. Hard
Choose difficulty: 3
1. X
2. O
Choose your symbol: 1
1. You
2. Computer
Who moves first? 2
   |   |
---+---+---
   |   |
---+---+---
   |   |
Player O played position 1

 O |   |
---+---+---
   |   |
---+---+---
   |   |
Player X, enter position (1-9): 5
```

</details>

---

## Difficulty Levels

| Level | Strategy class | Behavior |
|---|---|---|
| **Easy** | `RandomStrategy` | Plays a random empty cell |
| **Medium** | `MediumStrategy` | Wins if it can, blocks the opponent's winning move, otherwise plays randomly |
| **Hard** | `MinimaxStrategy` | Searches the whole game tree with Minimax and never loses |

---

## Architecture

![UML class diagram](docs/uml_class_diagram.png)

| Class | Responsibility |
|---|---|
| `Board` | Holds the 3x3 grid, places marks, detects a winner or a draw, and resets |
| `Player` | Abstract base class with a pure virtual `chooseMove` and a symbol |
| `HumanPlayer` | Reads and validates a move from the keyboard |
| `ComputerPlayer` | Delegates move selection to a `Strategy` and can swap it at runtime |
| `Strategy` | Interface that defines how the computer chooses a move |
| `RandomStrategy`, `MediumStrategy`, `MinimaxStrategy` | Concrete strategies for the three difficulty levels |
| `Game` | Runs the game loop, alternates turns, and tracks the score |

### Ownership

- `Game` **contains** its `Board` (composition) and only **uses** the two players, so it never deletes them.
- `main` creates the players and deletes them at the end.
- `ComputerPlayer` owns its `Strategy` and deletes it in its destructor. Base-class destructors are `virtual`, so deleting through a base pointer is safe.

---

## OOP Concepts

| Concept | Where it appears |
|---|---|
| **Abstraction** | `Player` and `Strategy` are abstract, with pure virtual `chooseMove` methods |
| **Inheritance** | `HumanPlayer` and `ComputerPlayer` inherit from `Player`. The three strategies implement `Strategy` |
| **Polymorphism** | `Game` works only with `Player*`, so it never needs to know whether a player is human or computer. `ComputerPlayer` calls `Strategy::chooseMove` without knowing which strategy it holds |
| **Encapsulation** | `Board` keeps its grid private and changes it only through validated methods such as `placeMark` |
| **Strategy pattern** | The difficulty changes through `ComputerPlayer::setStrategy`, with no change to `ComputerPlayer` itself |
| **Composition** | `Game` contains a `Board` |
| **Association** | `Game` uses two `Player` objects, and `ComputerPlayer` uses a `Strategy` |

---

## Testing

The tests use a small helper (`tests/TestUtils.h`) that prints `[PASS]` or `[FAIL]` for each check, so no external library is needed.

| Test suite | Checks | Build command |
|---|---|---|
| Board | 19 | `g++ -Iinclude -Itests tests/test_board.cpp src/Board.cpp -o test_board` |
| Strategies | 8 | `g++ -Iinclude -Itests tests/test_strategies.cpp src/Board.cpp src/RandomStrategy.cpp src/MediumStrategy.cpp src/MinimaxStrategy.cpp -o test_strategies` |

Run `test_board` and `test_strategies` the same way as the game.

| Test file | What it covers |
|---|---|
| `test_board.cpp` | 3 row wins, 3 column wins, 2 diagonal wins, draw, empty board, rejected moves, reset |
| `test_strategies.cpp` | Random picks a valid cell, Medium and Minimax win and block, Medium prefers winning over blocking, Minimax never loses to Random, Minimax vs Minimax is a draw |

<details>
<summary><b>Expected output</b></summary>

```
Passed: 19 | Failed: 0
```

```
Passed: 8 | Failed: 0
```

</details>

---

## Project Structure

```
tic-tac-toe-cpp/
├── include/
│   ├── Board.h
│   ├── Player.h
│   ├── HumanPlayer.h
│   ├── ComputerPlayer.h
│   ├── Strategy.h
│   ├── RandomStrategy.h
│   ├── MediumStrategy.h
│   ├── MinimaxStrategy.h
│   └── Game.h
├── src/
│   ├── main.cpp
│   ├── Board.cpp
│   ├── Player.cpp
│   ├── HumanPlayer.cpp
│   ├── ComputerPlayer.cpp
│   ├── RandomStrategy.cpp
│   ├── MediumStrategy.cpp
│   ├── MinimaxStrategy.cpp
│   └── Game.cpp
├── tests/
│   ├── TestUtils.h
│   ├── test_board.cpp
│   └── test_strategies.cpp
├── docs/
│   ├── Uml_class_diagram.drawio
│   ├── uml_class_diagram.png
│   └── minimax_explanation.md
└── README.md
```

---

## Documentation

| Document | Description |
|---|---|
| [`docs/minimax_explanation.md`](docs/minimax_explanation.md) | How the Minimax algorithm works, with scoring rules, pseudocode and worked examples |
| [`docs/uml_class_diagram.png`](docs/uml_class_diagram.png) | UML class diagram (editable source: `docs/Uml_class_diagram.drawio`) |

---

## Future Improvements

- A graphical interface (for example with SFML) on top of the existing game logic
- Alpha-beta pruning to speed up Minimax on larger boards
- Support for larger boards (4x4 and 5x5)

---

## Author

**Shahd Reda**<br>
Faculty of Artificial Intelligence, Kafr El-Sheikh University

[![LinkedIn](https://img.shields.io/badge/LinkedIn-Shahd%20Reda-0A66C2?logo=linkedin&logoColor=white)](https://www.linkedin.com/in/shahd-reda-6b6609392)
