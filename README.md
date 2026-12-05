# Snake Game

A terminal Snake game written in C, with a random map, obstacles, and three boosters.

> **Status:** work in progress. The map, snake head movement, and wall/obstacle collision are done. Eating food, the snake body, boosters, win/restart, and advanced features are still being built.

## Team

| Student ID | Contribution (parts worked on) |
| --- | --- |
| F74154100 | All parts (solo project): map system, snake movement, booster system, advanced features, README, itch.io upload |

## Links

- **Playable game (itch.io):** <TODO: add link>
- **10-minute code walkthrough video:** <TODO: add link>
- **1-minute showcase video:** <TODO: add link>

## About the Game

A classic Snake game that runs in the terminal. The player chooses the size of the map, then guides the snake to eat food while avoiding obstacles, the walls, and its own body. <TODO: add one sentence about what makes this version different, once the advanced features are decided.>

## How to Build and Run

- **Language:** C
- **Compiler / tools:** gcc
- **Platform:** Windows only (uses `conio.h` and `windows.h`)

**Build**

```
gcc -std=c99 -Wall -Wextra snake.c -o snake
```

**Run**

```
.\snake
```

## Controls

- **Move:** W / A / S / D (up / left / down / right). The snake keeps moving in its current direction when no key is pressed, and it cannot turn 180 degrees directly.
- <TODO: other keys such as quit / restart>

## Features

### Basic Part

- **Map system (in progress):**
  - Done:
    - At the start, the player enters the width and height of the map (minimum 5, maximum 40). Invalid input is asked again.
    - The map is one block of memory made with `malloc`. Cell `(x, y)` is stored at `map[y * width + x]`.
    - Each cell holds one character: empty, obstacle (`#`), food, or snake head.
    - Obstacles (about 5% of the map) and food are placed on random empty cells with `rand()`. A small area around the centre is kept free for the snake's starting position.
    - The map is drawn with a border. Each cell is printed twice so it looks square in the terminal. The screen is updated in place by moving the cursor back to the top-left corner.
    - The snake head starts in the centre and moves one cell per step in its current direction (`move_head`). The direction is changed by key presses (`move_detection`, which uses a pointer to change `dir`).
    - Collision: the game ends when the next cell is outside the map or an obstacle (`is_blocked`). The bounds are checked before reading the map array, so no memory outside the map is read.
  - *Planned:* eating food (grow, score, new food), snake body, hitting itself, win condition, restart prompt.
- **Booster system (planned):** Speed Booster, Size Reducer, and Extra Life. The booster type will be chosen with `rand()`.

### Advanced Part

<TODO: list the advanced features and which tools or techniques were used, for example level system, colours, sound.>

## Tools and Libraries Used

- C standard library (`stdio.h`, `stdlib.h`, `time.h`)
- Windows-specific: `conio.h` (`_kbhit`, `_getch` for key input without waiting), `windows.h` (`Sleep` for step delay, console cursor control)

## Use of Generative AI

I used Claude (Anthropic) as a learning and coding assistant.

- **Map system:** The structure of the map code (1D `malloc` array, `place_random`, `near_center`, `print_map`) was written with Claude's help. I then went through each function with worked examples to understand it, such as calculating the index with `y * width + x`, tracing how `place_random` counts empty cells and picks the n-th one, and checking how `print_map` loops over rows and columns. I tested the program myself, including invalid input.
- **Movement and collision:** I wrote `move_detection`, `move_head`, and `is_blocked` myself, after Claude explained the ideas (using `_kbhit` before `_getch`, passing pointers to change values, checking bounds before reading the map). Claude reviewed them and pointed out one bug in my first `move_head` (the result of `*headY - 1` was not stored back). I fixed it and tested all four directions, the walls, and the obstacles.
- **Cursor reset (`reset_cursor`):** The idea of moving the cursor to (0, 0) instead of clearing the screen was based on a Snake example I found, and the code was written with Claude's help. I understand it as: get the console handle, choose the coordinate (0, 0), and move the cursor there.
- <TODO: update this section as more parts are written, saying which parts were AI-assisted and how I checked them. The same disclosure must also appear in the code comments.>

## Notes

<TODO: anything else the TAs should know.>