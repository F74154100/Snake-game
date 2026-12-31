# Snake Game

A terminal Snake game written in C, with a random map, obstacles, and three boosters.

> **Status:** work in progress. The basic part is done (map, snake, food, collisions, score, win, restart, and the three boosters). Advanced features are still being built.

## Team

| Student ID | Contribution (parts worked on) |
| --- | --- |
| F74154100 | All parts (solo project): map system, snake movement, booster system, advanced features, README, itch.io upload |

## Links

- **Playable game (itch.io):** <TODO: add link>
- **10-minute code walkthrough video:** <TODO: add link>
- **1-minute showcase video:** <TODO: add link>

## About the Game

A classic Snake game that runs in the terminal. The player chooses the size of the map, then guides the snake to eat food while avoiding obstacles, the walls, and its own body. Some food is followed by a mystery booster (`?`) that can speed the snake up, shorten it, or give it an extra life. <TODO: add one sentence about what makes this version different, once the advanced features are decided.>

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
- **After a round:** press Y to play again or N to exit.

## Features

### Basic Part

- **Map system (done):**
  - At the start, the player enters the width and height of the map (minimum 5, maximum 40). Invalid input is asked again.
  - The map is one block of memory made with `malloc`. Cell `(x, y)` is stored at `map[y * width + x]`.
  - Each cell holds one character: empty, obstacle (`#`), food, booster (`?`), snake head, or snake body.
  - Obstacles (about 5% of the map) and food are placed on random empty cells with `rand()`. A small area around the centre is kept free for the snake's starting position.
  - The map is drawn with a border. The screen is updated in place by moving the cursor back to the top-left corner (`draw_frame`), which also shows the score and the lives.
  - The snake is stored in a `struct Snake`: two `malloc`-ed arrays with the x and y position of every body part (index 0 is the head), the current length, and the number of lives.
  - Every step, the direction is updated from the keyboard (`move_detection`), the snake moves one cell (`move_head`, `move_snake_body`), and the map is updated: the old tail is erased (not when food was eaten), the old head becomes body, and the new head is drawn.
  - Eating food makes the snake one cell longer and a new food is placed with `rand()`.
  - Collision: the next cell is checked before moving (`is_blocked`). It is blocked if it is outside the map, an obstacle, or the snake's own body. The bounds are checked before the map is read, so no memory outside the map is accessed.
  - Score: +10 for each food eaten. Win condition: the snake reaches a target length (a quarter of the number of map cells, at most 20). An `enum GameResult` records whether the player won or lost.
  - After a round ends, the player is asked whether to play again. `main` only seeds `rand()` and repeats `play_round()` while `ask_play_again()` returns 1.
- **Booster system (done):**
  - After the snake eats food, there is a 1 in 4 chance that a booster (`?`) is placed on a random empty cell.
  - When the snake eats a booster, `apply_booster` picks one of three effects with `rand()`, stored as an `enum BoosterType`:
    - **Speed Booster:** the waiting time between steps is reduced by 50 ms, down to a minimum, so the snake moves faster.
    - **Size Reducer:** the snake loses 2 body parts (but keeps at least its head). The removed parts are also erased from the map.
    - **Extra Life:** the number of lives increases by 1.
  - When the snake hits something and still has more than one life, it loses one life, the game pauses for one second so the player can turn, and the round continues. The round ends when the last life is lost.
- **Pointers:** no global variables are used. Functions that change values receive pointers (for example `move_detection(int *dir)`, `move_head(int *headX, int *headY, int dir)`, `apply_booster(..., int *delay)`, and functions that take `struct Snake *`). The map and the snake arrays are allocated with `malloc` and released with `free`.
- **Functions:** the game logic is split into small functions (for example `ask_size`, `create_map`, `place_random`, `is_blocked`, `move_snake_body`, `apply_booster`, `draw_frame`, `play_round`, `ask_play_again`), so `main` stays short.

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
- **Snake body (`struct Snake`):** The design (a struct with two arrays of body positions, and the "shift every part forward by one" idea for moving, with growing done by increasing the length first) was explained by Claude. I wrote `init_snake`, `free_snake`, `move_snake_body`, and the new main-loop code myself. Claude's review found these mistakes, which I fixed: an extra `*` in `*snake->bodyX = malloc(...)`, returning `NULL` instead of `0` from an `int` function, `==` used instead of `=` when drawing the body on the map, and a snake variable declared after the struct definition, which would have been a global variable. I tested that the snake grows, follows the head, leaves no leftover tail, and that hitting its own body ends the game.
- **Score, win, and restart (`play_round`, `ask_play_again`, `enum GameResult`):** Claude explained the ideas (an `enum` to tell a win from a loss, moving one round of the game into its own function, reading a key with `_getch` after clearing leftover key presses). I wrote the code myself. Claude's review found these mistakes, which I fixed: `return 1;` inside a `void` function, a missing `return` in `ask_play_again` when a key other than Y or N was pressed, and the win check placed before the last frame was drawn. I tested losing, winning on a 5x5 map, playing several rounds in a row, and exiting.
- **Boosters (`apply_booster`, lives, `draw_frame`):** Claude explained the design (an `enum` for the three booster types, passing `int *delay` so a function can change the speed, erasing the removed body parts from the map when the snake shrinks, and the order of the steps in the main loop). Claude gave a skeleton of `apply_booster` with the speed and extra-life parts, and an example of the "lose a life, pause for one second, continue" code. I wrote the shrink part, `draw_frame`, and the changes in the main loop, and I went through each line to understand it. Claude's review found these mistakes, which I fixed: `delay - 50;` without storing the result, a minimum-speed check written the wrong way round, and the tail being erased even when the snake had just eaten food (which made the snake grow one step late). I tested each booster by temporarily forcing its type, and tested losing a life and turning during the pause.
- <TODO: update this section as more parts are written, saying which parts were AI-assisted and how I checked them. The same disclosure must also appear in the code comments.>

## Notes

<TODO: anything else the TAs should know.>