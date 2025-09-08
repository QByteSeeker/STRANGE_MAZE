# Brainfuck Maze Game

A maze game entirely in the esoteric programming language `BrainFuck`. *Let's call it `BF` next times: Don't want to be considered as a psycho :)*

This project serves as a deep dive into low-level programming concepts, memory management, and algorithm implementation under extreme constraints. *Why this? Just for **FUN***

**Without further delay,** here is an *"aperçu"* of the rendering:

![Gameplay Screenshot](screenshot.png)

So:

## Table of Contents
- [About the Project](#about-the-project)
- [Features](#features)
- [How to Run](#how-to-run)
- [Technical Deep Dive](#technical-deep-dive)
- [Author](#author)

## About the Project

This is a classic maze game where the player, represented by `P`, must navigate a maze to reach the exit, `E`, while avoiding walls (`#`). The entire game logic—from rendering the screen to handling player input using only the eight commands of the Brainfuck language (`>`, `<`, `+`, `-`, `.`, `,`, `[`, `]`).

That said, this project was primarily undertaken to discover the language called `BF`, to explore the limits of minimalist programming and to test how far I could go with such basic instruction set.

## Features

- **An unique and static maze**: Navigate a large, pre-defined 15x20 maze.
-   **Interactive Gameplay**: Control the player character.
    - **E:** UP
    - **F:** RIGHT
    - **D:** DOWN
    - **S:** LEFT
-   **ASCII Graphics**: Classic terminal-based rendering.
-   **Collision Detection**: The player cannot move through walls. This ends the game :)
-   **Win Condition**: The game ends with a victory message when the player reaches the exit.
-   **Pure Brainfuck**: No external libraries or debuggers used (works with any standard BF interpreter).
-   **Owned Interpreter:** I've implemented my own interpreter in `C` language (pretty easy because of only 8 commands *(instructions? ;)*).

## How to Run

### Pre-requisites

- An **Unix-like environment** (Linux, macOS, or WSL on Windows).
- A **C compiler** (e.g., `gcc` or `clang`).

### Steps

1.  **Clone the repository** on your local machine:
    ```sh
    git clone https://github.com/QByteSeeker/STRANGE_MAZE.git maze_game
    ```

2.  **Naviguate into the project folder:**
    ```sh
    cd maze_game
    ```

3. **Compile the interpreter**:
    ```sh
    gcc -o mybf interpreter.c
    ```

4.  **Make the script executable:**
    ```sh
    chmod +x run_game.sh
    ```

5.  **Run the game:**
    ```sh
    ./run_game.sh
    ```

6.  **Play the Game!**

- The input is case-sensitive (use capitals).

***Note:*** *Press `Enter` after each key press if your terminal requires it.*

## Technical Deep Dive

The entire state of the game is managed within a 1-dimensional array of memory cells (the "tape"). Careful planning of the memory layout is critical.

### Memory Layout

The entire game state is managed on a single, 1-dimensional tape of memory cells. A careful and strict organization of this tape is the most critical aspect of the project's design. The memory is divided into the following logical sections:

| Cell Index(es) | Category | Description |
| :--- | :--- | :--- |
| `1 - 300` | **Screen Buffer** | A large block of 300 cells (for a 15x20 grid) that stores the static maze layout. Each cell holds a value representing a wall (`#`), a path (` `), or the exit (`E`). This buffer is re-initialized from the program's code on every frame. |
| `302 - 307` | **Core Game State & Input** | Essential variables that define the game's current state. <br> • `302: game_state`: The main loop flag (1=running, 0=stopped). <br> • `303: input`: Stores the raw ASCII value from the keyboard. <br> • `304-305: tmp_input_*`: Temporary cells for testing the input. <br> • `306, 307: player_y, player_x`: The player's current coordinates. |
| `308 - 325` | **Rendering Engine Work Cells**| A large block of temporary cells and flags used exclusively by the screen rendering loop. This includes loop counters (`y_counter`, `x_counter`), current drawing coordinates (`cur_y`, `cur_x`), numerous temporary cells for non-destructive copying (`tmp_*`), and flags (`y_flag`, `x_flag`, `player_flag`) to determine if the current cell being drawn is the player's location. |
| `326 - 331` | **Constants & Target Coordinates** | Storage for pre-calculated values to optimize the rendering loop and define the win condition. <br> • `326-329`: Pre-calculated ASCII values for `P`, `#`, `E`, and `newline`. <br> • `330, 331: target_y, target_x`: The exit's coordinates, used for the win condition check. |
| `332 - 338` | **Win Condition Logic** | A set of temporary cells and flags used after a player move to check for victory. They are used to compare `player_y/x` with `target_y/x` in a non-destructive way. |
| `339 - 340` | **Utility Cells** | Miscellaneous helper cells. <br> • `339-340`: Temporary cells used for the character-by-character printing of the "YOU WON!" message. |
| `341 - 342` | **Loose Condition Logic** | A pair of two cells used to check if the player actually touched a cell with a wall represented by `#` in order to stop the game and print the loose message |
| `0, 301` | **Fallback Cells** | These cells are intentionally left as `0` to serve as safe "landing spots" or boundaries for the data pointer, preventing infinite loops in certain scanning operations. |

### The Game Loop

The program is built around a single main loop that continues as long as `game_state` is non-zero. Inside this loop, the following sequence occurs:

1.  **Clear & Re-initialize Screen Buffer**: The 300 cells representing the maze are re-initialized with the map data on every frame.
2.  **Render Screen**: A nested loop iterates through each conceptual row (`y`) and column (`x`) of the 15x20 grid. While rendering, we check if the player touched the wall by setting a `wall_flag` to 0. *Pretty tricky huh :)*
3.  **Read Input**: The program waits for a single character input from the user.
4.  **Update State**: The player's coordinates (`player_y`, `player_x`) are modified based on the input.
5.  **Check Win or Loose Condition**: After updating the state, the player's new coordinates are compared to the exit coordinates.
    - If they match, the `game_state` flag is set to `0`, and a "YOU WON!" message is printed.
    - In the other hand, if the player touched a wall (`#`), the game is stopped, and a "LOOSE! You touched the wall!" message is printed.

## Author
**VUIDE Jordan** (📧 [ouendeufranck@gmail.com](mailto:ouendeufranck@gmail.com)) – A **curious coder** from ENSPY, passionately exploring the quirks of programming.
