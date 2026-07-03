# Project Report: Classic Snake Game in C

**Course Title:** Mini-Project in Computer Programming  
**Technology Used:** C Programming Language, Win32 Console API  
**Target Platform:** Windows Console Environment  

---

## Abstract

This project presents a console-based implementation of the classic **Snake Game** developed in the **C programming language**. The primary goal of this project is to apply core concepts of structured programming, file handling, and hardware-software interaction in a Windows environment. 

The application utilizes non-blocking keyboard input processing to facilitate continuous movement and implements real-time coordinate transformations using one-dimensional arrays to model the snake's anatomy. Advanced features such as binary file serialization for saving and loading active game states, plain-text processing for persistent high-score logs, console screen buffer manipulation to eliminate display flickering, and synchronized audio feedback are incorporated using Windows APIs. The result is a highly responsive, resource-efficient, and complete interactive console game, suitable for a college-level academic mini-project submission.

---

## 1. Introduction

The Snake Game is a timeless classic in the history of arcade video games. Originating in the late 1970s as "Blockade," it gained massive popularity when it was pre-installed on Nokia mobile phones in 1997. The game mechanics are straightforward yet engaging: the player controls a growing line (the snake) that moves around a bounded grid, consuming food. As the snake eats food, it grows longer, and the game speed increases, thereby increasing the difficulty. The game terminates if the snake collides with the boundary walls or its own body.

This project implements the Snake Game using a **Console User Interface (CUI)**. Rather than relying on heavyweight, external graphical libraries or game engines, it utilizes low-level console features to render graphics. Developing the game in pure C provides an excellent opportunity to master data structures (such as arrays and structures), file systems, memory layout, and system calls.

---

## 2. Objectives

The specific objectives of this mini-project are:
1. **Apply Structured Programming Principles**: To organize logic into modular, readable, and highly reusable C functions such as `setup()`, `draw()`, `input()`, `logic()`, and `gameOver()`.
2. **Implement Real-time Interactive Control**: To handle continuous, non-blocking asynchronous user keystrokes using `<conio.h>` APIs.
3. **Incorporate Dynamic Speed Adjustment**: To design an algorithm that scales the snake's velocity in inverse proportion to the score, maintaining game engagement.
4. **Develop Persistent Storage Systems**: To implement high score saving via text files and mid-game state serialization (save/load) via binary files.
5. **Optimize Console Rendering**: To eliminate the characteristic screen flickering of console programs by using direct cursor coordinate overwriting rather than clearing the terminal.
6. **Provide Audio-Visual Feedback**: To integrate console colors and frequency-modulated audio feedback (beeps) for in-game actions.

---

## 3. System Requirements

### 3.1 Software Requirements
- **Operating System**: Windows 7/8/10/11 (due to reliance on `windows.h` console APIs).
- **C Compiler**: MinGW-GCC (v6.3.0 or higher) or MSVC (Microsoft Visual C++ compiler).
- **Integrated Development Environment (IDE)**: Visual Studio Code, Code::Blocks, Dev-C++, or a standard command prompt environment.
- **Terminal Emulator**: Windows Command Prompt (CMD) or Windows PowerShell.

### 3.2 Hardware Requirements
- **Processor**: Intel Pentium 4 / AMD Athlon 64 or newer (x86 or x64 architecture).
- **Memory (RAM)**: Minimum 512 MB.
- **Hard Disk Space**: Minimum 2 MB of free space (for source code, executable, and data files).
- **Input Devices**: Standard QWERTY Keyboard.
- **Output Devices**: Standard monitor (VGA/HDMI/built-in display) and internal/external speakers for sound effects.

---

## 4. System Design & Flow

### 4.1 Game Algorithm

The program operates using a structured sequence of execution:

1. **Start**:
   - Seed the random number generator using the system clock.
   - Configure console dimensions, hide the blinking cursor, and set the window title.
   - Load the persistent high score from `highscore.txt`.
2. **Main Menu Loop**:
   - Render the interactive menu options: New Game, Load Game, Difficulty Settings, High Score, Rules, Exit.
   - Wait for keyboard input.
   - If **New Game** is selected, proceed to Step 3.
   - If **Load Game** is selected, read the binary file `savegame.dat`. If it exists, populate game states and proceed to Step 4.
   - If **Difficulty** is selected, cycle the difficulty level and update the base speed and speed scaling variables.
   - If **Exit** is selected, terminate the program.
3. **Setup Phase**:
   - Reset the score to zero.
   - Position the snake head in the center of the board `(10, 10)` and its body segments to the left.
   - Set the initial movement direction to `STOP` (wait for player movement).
   - Generate food at a random coordinate `(foodX, foodY)` that does not overlap with any snake segment.
4. **Active Game Loop**:
   - **Draw Board**: Position the cursor at coordinate `(0, 0)`. Write the top border, then loop through rows to print borders, snake segments, food, and empty spaces. Print the bottom border followed by the score HUD.
   - **Capture Input**: Call `_kbhit()`. If true, read the key with `_getch()`. Modify direction `dir` based on the key pressed (W/A/S/D). If the key is 'P', pause the game and open the pause menu.
   - **Execute Game Logic**:
     - Shift the tail coordinates forward in the coordinate arrays.
     - Move the head in the direction of `dir`.
     - Check if the head coordinates match the boundaries or any body segment coordinate. If yes, trigger **Game Over** and exit loop.
     - Check if the head coordinate matches the food coordinate. If yes, add points to the score, increment the snake length, play a tone, and generate a new food location.
   - **Speed Delay**: Calculate current delay: $\text{delay} = \text{baseSpeed} - (\text{score} / 10) \times \text{speedDecrement}$. Clamp the value to a minimum of 30 ms. Sleep for this duration.
   - Repeat the Active Game Loop.
5. **Game Over Phase**:
   - Play a falling buzzer audio effect.
   - Compare the current score against the high score; if higher, write the new high score to `highscore.txt`.
   - Clear screen and display final score, high score, and a prompt: "1. Play Again", "2. Return to Main Menu".
   - If **1**, return to Step 3. If **2**, return to Step 2.

---

### 4.2 System Flowchart (Mermaid)

The operational flow of the application is visualized in the following diagram:

```mermaid
graph TD
    A([Start Program]) --> B[Initialize Console & Load High Score]
    B --> C{Main Menu Screen}
    
    C -->|Option 1| D[setup: Reset Game Variables]
    C -->|Option 2| E[loadGame: Read savegame.dat]
    C -->|Option 3| F[Toggle Difficulty & Speed] --> C
    C -->|Option 4| G[Display High Score] --> C
    C -->|Option 5| H[Display Instructions] --> C
    C -->|Option 6| I([Exit Program])
    
    E -->|Success| J[Clear Screen once]
    D --> J
    
    J --> K[draw: Redraw Board at 0, 0]
    K --> L[input: Capture non-blocking keypress]
    L --> M{Is P pressed?}
    
    M -->|Yes| N[Pause Menu: Save / Load / Resume / Quit]
    N -->|Resume/Load| J
    N -->|Quit to Menu| C
    
    M -->|No| O[logic: Shift coordinates & move Head]
    O --> P{Collision Detected?}
    
    P -->|Yes| Q[gameOver: Play Buzz & Update highscore.txt]
    P -->|No| R{Head at Food?}
    
    R -->|Yes| S[Grow snake, increase score, play Beep, generate new Food] --> T
    R -->|No| T[Sleep for current delay speed]
    
    T --> K
    
    Q --> U{Option selected?}
    U -->|1: Play Again| D
    U -->|2: Main Menu| C
```

---

## 5. Methodology & Implementation Details

To build a high-performance interactive application in the console, several platform-specific techniques were leveraged:

### 5.1 Non-Blocking Keyboard Input (`conio.h`)
In a typical console utility, reading user input via `scanf` or `getchar` is a blocking action—the program halts execution until the user presses Enter. For a real-time game, the snake must move continuously even if the player does not press a key. 

To achieve this, we use:
- `_kbhit()`: A function from `<conio.h>` that returns a non-zero value if a key has been pressed and is waiting in the console buffer, and returns 0 otherwise.
- `_getch()`: A function that retrieves the pressed character from the buffer immediately without displaying it on the screen and without waiting for Enter.

### 5.2 Flicker-Free Rendering (`windows.h`)
The standard approach to clearing a console screen is calling `system("cls")`. However, this command is highly resource-intensive (spawning a shell process) and causes the console to blank out momentarily before printing. If called every frame (e.g., 10 times a second), it produces severe screen flickering.

To solve this, this project implements **cursor repositioning**:
- The console is cleared using `system("cls")` only once when entering the game.
- In every iteration of the drawing phase, `SetConsoleCursorPosition()` is called to move the drawing cursor back to coordinate `(0, 0)`.
- The new frame overwrites the characters printed in the previous frame.
- An optimization function `setPrintColor()` caches the current console color attribute and only executes the system call `SetConsoleTextAttribute()` when a different color is required, reducing CPU context-switching.

### 5.3 Collision & Snake Movement Mathematics
The snake's body is modeled using two parallel arrays: `snakeX[]` and `snakeY[]`. The first index `0` represents the coordinates of the head, while indices `1` to `snakeLength - 1` store the coordinates of the body segments.

- **Shifting Segment Coordinates**: When the snake moves, each segment of the body must move to the location of the segment ahead of it. This is calculated backwards from the tail to index 1:
  $$x[i] = x[i - 1], \quad y[i] = y[i - 1]$$
- **Head Update**: The head coordinates `(x[0], y[0])` are updated based on the active movement direction:
  $$\begin{aligned}
  \text{UP} &\implies y[0] = y[0] - 1 \\
  \text{DOWN} &\implies y[0] = y[0] + 1 \\
  \text{LEFT} &\implies x[0] = x[0] - 1 \\
  \text{RIGHT} &\implies x[0] = x[0] + 1 
  \end{aligned}$$
- **Growth Mechanic**: When the snake head lands on food, we increase the length variable: `snakeLength++`. The new segment is appended at the old tail's coordinate, which was cached prior to the coordinate shifting process.

### 5.4 Binary and Text File Handling
- **High Scores**: The high score is saved in `highscore.txt` as a simple ASCII integer. Using `fscanf` and `fprintf` makes reading and writing fast and highly inspectable.
- **Mid-game Save States**: Because a game state consists of numerous variables (head and body coordinates, length, direction, score, and difficulty settings), saving this to text can be tedious. Instead, a structure `SaveState` packages these variables into a contiguous memory block. By using `fopen` with mode `"wb"` (write binary) and `"rb"` (read binary), the game writes the entire structure in a single operation via `fwrite(&state, sizeof(SaveState), 1, file)` and reads it back via `fread`.

---

## 6. Code Architecture & Line-by-Line Explanation

The file `snake_game.c` is structured logically to separate headers, globals, game control flow, and hardware interactions.

### 6.1 Libraries & Global Definitions (Lines 1–60)
- **Lines 23–27**: Standard C headers:
  - `<stdio.h>`: For standard printing (`printf`) and file handling (`fopen`, `fclose`, etc.).
  - `<stdlib.h>`: For random number generation (`rand`, `srand`) and shell commands (`system`).
  - `<conio.h>`: For non-blocking console keyboard checking (`_kbhit`, `_getch`).
  - `<windows.h>`: For cursor manipulation (`SetConsoleCursorPosition`), colors, and delays (`Sleep`).
  - `<time.h>`: For seeding the random number generator (`time`).
- **Lines 30–31**: Board constants `WIDTH` and `HEIGHT` set to `20`.
- **Lines 34–40**: Console color codes from the Win32 library.
- **Lines 43–49**: Enumeration `Direction` modeling the state of movement.
- **Lines 52–61**: Structure `SaveState` grouping game variables for file serialization.

### 6.2 Global Game Variables (Lines 63–79)
- **Lines 64–65**: Arrays `snakeX[100]` and `snakeY[100]` representing snake segment coordinates.
- **Line 66**: Integer `snakeLength` indicating active segments.
- **Lines 67–68**: Coordinates `foodX` and `foodY`.
- **Lines 69–74**: Performance metrics and states: `score`, `highScore`, `difficulty`, `baseSpeed`, `speedDecrement`, `isGameOver`, and status flags (`exitGameFlag`, `gameLoaded`, `quitToMenu`).
- **Line 77**: Global direction tracker `dir`.
- **Line 78**: `currentAttr` variable used to cache console colors.

### 6.3 Program Entry Point: `main()` (Lines 83–149)
- **Line 87**: Seeds the random engine: `srand(time(NULL))`.
- **Line 90**: Calls `initializeConsole()` to set screen size and hide the blinking terminal cursor.
- **Line 93**: Loads the high score: `highScore = readHighScore()`.
- **Line 95**: Outer program loop. Keeps running until the user selects 'Exit' in the menu.
- **Line 97–102**: Checks if we are starting fresh. If so, displays the interactive menu `showMenu()`.
- **Line 104**: Sets up a loop condition `playAgain = 1` allowing quick restarts without returning to the main menu.
- **Line 107–111**: Invokes `setup()` to set starting variables, or resets `gameLoaded` to false if we resumed a loaded save.
- **Line 114**: Clears the screen using `system("cls")` once before the frame render cycle.
- **Line 117–126**: Active Game loop:
  - Calls `draw()` to redraw screen.
  - Calls `input()` to process key presses.
  - Calls `logic()` to update coordinates and check collisions.
  - Decreases delay (`Sleep`) as the score increases to make the speed faster. Clamps the delay to 30ms to maintain playability.
- **Line 129–133**: Handles manual pauses/quits. If `quitToMenu` is set, breaks the active loop to return to the main menu.
- **Line 135–142**: Checks `gameOver()` response. If it returns 1, the player selected "Play Again", resetting the loop. If 0, the loop terminates to return to the main menu.

### 6.4 Console Configuration: `initializeConsole()` (Lines 151–168)
- **Lines 156–159**: Accesses console metadata using `CONSOLE_CURSOR_INFO` and sets `bVisible = FALSE` to hide the cursor, preventing visual bugs when rendering.
- **Line 163**: Executes `system("mode con: cols=65 lines=28")` to resize the terminal window.
- **Line 167**: Configures the title bar text using `SetConsoleTitle()`.

### 6.5 Interactive Main Menu: `showMenu()` (Lines 170–270)
- **Lines 175–199**: Renders the ASCII art header and menu choices. The active difficulty level is color-coded using `setColor()`.
- **Lines 202–215**: Processes selection keys. Inputting '1' starts a new game. '2' calls `loadGame()`, which updates game settings if a file exists.
- **Lines 216–222**: Inputting '3' cycles the difficulty level (1 -> 2 -> 3 -> 1) and calls `updateSpeedSettings()` to recompute base delays.
- **Lines 223–236**: Inputting '4' displays the persistent high score.
- **Lines 237–264**: Inputting '5' displays the game rules and keyboard controls.
- **Lines 265–268**: Inputting '6' flags the exit variable to shut down the program.

### 6.6 Game Setup: `setup()` (Lines 272–295)
- **Lines 273–275**: Resets the game state and sets the starting direction to `STOP`.
- **Lines 278–279**: Positions the head coordinates in the center of the board.
- **Lines 282–285**: Sets up the body segments horizontally to the left of the head.
- **Lines 287–291**: Resets the score, loads the high score, and calls `updateSpeedSettings()`.
- **Line 294**: Places the first food item on the board by calling `generateFood()`.

### 6.7 Board Drawing: `draw()` (Lines 297–369)
- **Line 299**: Relocates the output pointer to `(0, 0)` via `setCursorPosition()`.
- **Lines 302–306**: Prints the top wall using the Cyan color attribute.
- **Lines 309–344**: Nested loops checking grid cell contents.
  - Prints left border `#`.
  - For each cell, checks if it is the snake head (prints green `'O'`), a body segment (prints dark green `'o'`), or food (prints red `'*'`). Otherwise, prints a blank space.
  - Prints right border `#` and a newline.
- **Lines 347–351**: Prints the bottom wall border.
- **Lines 354–368**: Displays current score, high score, and difficulty level. Prints key instructions.

### 6.8 Keyboard Processing: `input()` (Lines 371–414)
- **Line 372**: Invokes `_kbhit()` to check if a key is available in the buffer.
- **Line 373**: Reads the key using `_getch()`.
- **Lines 374–412**: Modifies `dir`. To prevent reversing directly into itself, the code checks if the new direction is the opposite of the current direction. For example, pressing S (Down) is ignored if the snake is currently moving Up. If P is pressed, plays a sound and opens the `pauseMenu()`.

### 6.9 Logic Engine: `logic()` (Lines 416–488)
- **Line 418**: If `dir == STOP`, waits for player's first input.
- **Lines 421–422**: Backs up the tail coordinates in variables `oldTailX` and `oldTailY`.
- **Lines 425–428**: Shifts the body coordinates forward in the arrays.
- **Lines 431–448**: Increments or decrements coordinates based on the direction `dir`.
- **Lines 451–454**: Checks for wall collisions. If out of bounds, sets `isGameOver = 1`.
- **Lines 457–462**: Checks for self-collision by looping through the body arrays.
- **Lines 465–487**: If the head overlaps with the food:
  - Adds points based on difficulty (+10 for Easy, +15 for Medium, +20 for Hard).
  - Appends the new tail segment at `(oldTailX, oldTailY)`.
  - Plays a short beep sound (`Beep(1200, 80)`).
  - Spawns a new food item by calling `generateFood()`.

### 6.10 Game Over screen: `gameOver()` (Lines 490–535)
- **Lines 492–493**: Plays a falling two-tone frequency beep (`400Hz` and `250Hz`).
- **Lines 495–501**: Clears screen and prints "GAME OVER".
- **Lines 504–513**: Compares score against the high score. If a new high score is set, writes it to `highscore.txt` and displays a congratulatory message.
- **Lines 516–534**: Waits for input. If '1' is pressed, resets `isGameOver` and returns `1` (restart). If '2', returns `0` (return to main menu).

### 6.11 Pause Dialog: `pauseMenu()` (Lines 537–590)
- **Lines 538–548**: Clears screen and prints the Pause Menu options: Resume, Save, Load, Quit.
- **Lines 550–589**: Waits for input:
  - '1': Returns to resume the game.
  - '2': Invokes `saveGame()`, displays success message, and resumes.
  - '3': Invokes `loadGame()` and resumes.
  - '4': Sets `isGameOver = 1` and `quitToMenu = 1`, and exits.

### 6.12 Food Generator: `generateFood()` (Lines 592–609)
- **Lines 593–608**: Runs a loop to select a random `(x, y)` coordinate. Compares the selected coordinate against the head and body segment coordinates to prevent spawning food on the snake.

### 6.13 State Serialization: `saveGame()` & `loadGame()` (Lines 611–670)
- **Lines 611–637**: Writes all active game state variables to a binary file `savegame.dat`.
- **Lines 639–670**: Reads the data back from `savegame.dat` to restore the game state.

### 6.14 Files and Color Settings (Lines 672–718)
- **Lines 672–684**: Reads `highscore.txt`. If the file does not exist, returns `0`.
- **Lines 686–694**: Writes the updated high score to `highscore.txt`.
- **Lines 696–706**: Adjusts speed values:
  - Easy: base speed = 180ms, decreases by 5ms per 10 points.
  - Medium: base speed = 120ms, decreases by 8ms per 10 points.
  - Hard: base speed = 70ms, decreases by 12ms per 10 points.
- **Lines 708–717**: Sets console text colors. Caches the active attribute to minimize Win32 system call overhead.
- **Lines 713–718**: Sets console cursor position using `SetConsoleCursorPosition`.

---

## 7. Results & Compilation Instructions

### 7.1 Compilation
To compile the game, open Windows Command Prompt or PowerShell, navigate to the folder containing `snake_game.c`, and run:
```bash
gcc -O2 snake_game.c -o snake_game.exe
```
This command compiles the code with optimizations (`-O2`) and generates the executable file `snake_game.exe`.

### 7.2 Running the Game
To start the game, run:
```bash
.\snake_game.exe
```

### 7.3 Expected Outputs

1. **Start Menu Screen**: An ASCII border menu is printed. Selecting option 3 cycles the difficulty from Easy (Green) to Medium (Yellow) to Hard (Red).
2. **Active Game Board**: Renders a 22x22 bounded Cyan box. The snake is represented by a green head `O` and body `o`, moving continuously. The food is represented by a red `*`.
3. **Sound**: When the snake eats food, a short beep is heard. On game over, a falling buzzer tone is heard.
4. **Pause state**: Pressing 'P' clears the screen and opens the Pause menu. Saving here creates `savegame.dat` in the local directory.
5. **Game Over screen**: Shows the final score and checks for high scores. Saving a new high score writes it to `highscore.txt`.

---

## 8. Discussion

### 8.1 Advantages
- **Cross-Compiler Compatibility**: The codebase compiles out of the box using both GCC (MinGW) and Microsoft Visual Studio (MSVC) without modification.
- **Zero-Flicker Screen Manipulation**: By avoiding sequential calls to `system("cls")` and using cursor repositioning, the game runs smoothly.
- **Optimized System Calls**: Color changes are cached, preventing repetitive console API calls.
- **Persistence**: Players can save and load games, and high scores are saved even after closing the program.
- **Resource Efficient**: Operating in the console, the program consumes minimal RAM and CPU cycles.

### 8.2 Limitations
- **Platform Specific**: Relying on Windows APIs (`windows.h` and `<conio.h>`), the game cannot compile on Linux or macOS without modification (e.g., using `ncurses`).
- **Grid Resolution**: As a console game, the resolution is limited to character cells rather than individual pixels.
- **Audio Limitations**: The `Beep()` function is synchronous, which can cause minor, imperceptible frame pacing spikes on older hardware.

### 8.3 Future Enhancements
- **Multiplayer Mode**: Adding a second snake controlled via other keys (e.g., arrow keys) for local co-op.
- **Obstacles**: Introducing custom wall layouts or static barriers within the board as difficulty levels increase.
- **Cross-Platform Compatibility**: Using conditional preprocessor commands (`#ifdef _WIN32`) to implement compatibility for Linux/macOS using standard terminal control codes or `ncurses`.
- **Graphical GUI**: Migrating the game logic to a graphical library such as SDL2, Raylib, or OpenGL.

---

## 9. Conclusion

The Snake Game was successfully implemented in pure C using standard Windows console libraries. By managing coordinates using structures and arrays, integrating non-blocking keyboard interrupts, and optimizing rendering using console APIs, the game runs smoothly and responsively. Implementing file handling for state saving and high scores highlights the utility of structured programming and persistence in software development. This project meets all specified mini-project requirements and serves as a solid foundation for college-level study in software development and structured C programming.
