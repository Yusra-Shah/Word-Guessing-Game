# Word Guessing Game

A console-based word guessing game built in C++, featuring single-player and multiplayer modes, 17 word categories, a persistent leaderboard, and a colorful terminal UI.

**Semester 1 Final Project** | Sukkur IBA University  
**Team:** Technical Trio | Section G | December 2024

---

## Table of Contents

- [About the Project](#about-the-project)
- [Features](#features)
- [Game Modes](#game-modes)
- [Word Categories](#word-categories)
- [How to Compile and Run](#how-to-compile-and-run)
- [Gameplay Screenshots](#gameplay-screenshots)
- [Code Structure](#code-structure)
- [Team and Contributions](#team-and-contributions)

---

## About the Project

This Word Guessing Game challenges players to reveal a hidden word by guessing one letter at a time, similar to the classic Hangman game. It was developed as the Semester 1 final project and is designed to be both educational and entertaining, helping users improve vocabulary across a wide range of topics.

The game runs entirely in the terminal with colored output, real-time Pakistani Standard Time display, and a file-backed leaderboard that persists between sessions.

---

## Features

- Single Player Mode: Guess a randomly selected word from your chosen category
- Multiplayer Mode: Two players take turns; Player 1 sets the word, Player 2 guesses
- 17 Word Categories with over 500 unique words across diverse topics
- Lives System: 5 lives per round, lose one for every wrong letter
- Persistent Leaderboard: Scores saved to file.txt and ranked across sessions
- Pakistani Time Display: Live PST clock shown on every screen
- Color-Coded UI: Terminal colors for feedback (green for correct, red for wrong)
- Input Validation: Handles invalid category and letter input gracefully

---

## Game Modes

### Single Player
1. Enter your name
2. Choose a category (1 to 17)
3. The game picks a random word from that category
4. Guess letters one at a time, you have 5 lives
5. Win by revealing the full word, lose when lives hit 0
6. Your score is recorded to the leaderboard

### Multiplayer
1. Both players enter their names
2. Players take alternating turns guessing letters
3. The first player to guess the word correctly wins the round
4. Scores are tracked on the shared leaderboard

---

## Word Categories

| No. | Category | No. | Category |
|-----|----------|-----|----------|
| 1 | Fruits | 10 | Body Parts |
| 2 | Vegetables | 11 | Clothing Items |
| 3 | Colors | 12 | Household Items |
| 4 | Birds | 13 | Weather |
| 5 | Countries | 14 | Drinks |
| 6 | Sports | 15 | Desserts |
| 7 | Jobs | 16 | Hobbies |
| 8 | School Supplies | 17 | Musical Instruments |
| 9 | Modes of Transport | | |

Each category contains 30 words, giving a total of 510+ unique words.

---

## How to Compile and Run

### Requirements
- A C++ compiler (g++ recommended)
- Windows OS (uses system("cls") for screen clearing and ANSI color codes)

### Compile

```bash
g++ word_guessing_game.cpp -o word_guessing_game
```

### Run

```bash
./word_guessing_game
```

Or simply double-click the provided word_guessing_game.exe on Windows.

### Notes
- The game creates a file.txt in the same directory to store leaderboard data
- Keep file.txt in the same folder as the executable to preserve scores between sessions
- ANSI color codes require a terminal that supports them (e.g., Windows Terminal, VS Code terminal)

---

## Gameplay Screenshots

**Main Menu**

![Main Menu](screenshots/main_menu.png)

**Category Selection**

![Category Selection](screenshots/category_selection.png)

**Single Player Gameplay**

![Gameplay](screenshots/gameplay.png)

**Game Over Screen**

![Game Over](screenshots/game_over.png)

**Multiplayer Mode**

![Multiplayer](screenshots/multiplayer.png)

**Leaderboard**

![Leaderboard](screenshots/leaderboard.png)

---

## Code Structure

```
word_guessing_game.cpp      # Main source file (single-file project)
word_guessing_game.exe      # Compiled Windows executable
file.txt                    # Auto-generated leaderboard data (created at runtime)
```

### Key Functions

| Function | Description |
|----------|-------------|
| displayPakistaniTime() | Converts UTC to PST and displays formatted date/time |
| updateLeaderboard() | Inserts a new score and re-sorts the leaderboard |
| displayLeaderboard() | Renders the ranked leaderboard in the terminal |
| clearLeaderboard() | Resets all scores and clears file.txt |
| loadLeaderboard() | Loads saved scores from file.txt on startup |
| singlePlayer() | Full single-player game loop |
| multiPlayer() | Full multiplayer game loop |
| main() | Menu loop, routes to game modes and leaderboard options |

### Data Structures

```cpp
struct Player {
    string name;
    int score;
};

Player leaderboard[1000000]; // Global leaderboard array
string words[18][32];        // 2D array: 18 categories x 30+ words each
```

---

## Team and Contributions

**Team Name:** Technical Trio  
**Section:** G | **Semester:** 1 | **University:** Sukkur IBA University

| Member | CMS ID | Contributions |
|--------|--------|---------------|
| Yusra Shah | 023-24-0216 | Multiplayer mode, UI/UX design, project report |
| Mushahid Hussain | 023-24-0242 | All leaderboard functions, demo video |
| Aftab Somroo | 023-24-0234 | Single player mode |

---

## License

This project was developed for academic purposes at Sukkur IBA University. All rights reserved by the authors.
