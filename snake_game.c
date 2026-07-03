/**
 * ============================================================================
 *                         COLLEGE MINI-PROJECT: SNAKE GAME
 * ============================================================================
 * Language: C (Programming Language)
 * Platform: Windows Console
 * Compiler: GCC / MinGW / MSVC
 *
 * Description:
 * A fully functional classic Snake game implemented in pure C. This project
 * includes features suitable for an academic submission, such as:
 *   - Interactive main menu with difficulty settings (Easy, Medium, Hard)
 *   - Continuous movement using non-blocking keyboard input (W, A, S, D)
 *   - Dynamic speed scaling as the player's score increases
 *   - Collision detection (walls and self)
 *   - File handling for saving and loading game progress (.dat binary files)
 *   - File handling for persistent High Score tracking (highscore.txt)
 *   - Real-time colorful rendering and audio feedback using Windows APIs
 *   - Pause, resume, and restart capabilities
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

// Game Board Dimensions
#define WIDTH 20
#define HEIGHT 20

// Color Attribute Constants (Win32 Console)
#define COLOR_WALL 11          // Cyan
#define COLOR_SNAKE_HEAD 10    // Bright Green
#define COLOR_SNAKE_BODY 2     // Dark Green
#define COLOR_FOOD 12          // Bright Red
#define COLOR_TEXT_PRIMARY 14  // Yellow
#define COLOR_TEXT_MUTED 7     // Light Gray
#define COLOR_ALERT 13         // Magenta

// Enumeration for Snake Directions
typedef enum {
    STOP = 0,
    LEFT,
    RIGHT,
    UP,
    DOWN
} Direction;

// SaveState Structure: Packages all critical game variables for saving/loading
typedef struct {
    int snakeX[100];
    int snakeY[100];
    int snakeLength;
    int dir;
    int foodX;
    int foodY;
    int score;
    int difficulty;
} SaveState;

// Global Variables
int snakeX[100];        // Array storing body X-coordinates
int snakeY[100];        // Array storing body Y-coordinates
int snakeLength;        // Current length of the snake
int foodX;              // X-coordinate of food
int foodY;              // Y-coordinate of food
int score;              // Current player score
int highScore;          // Persistent high score
int difficulty = 1;     // Difficulty level: 1 = Easy, 2 = Medium, 3 = Hard
int baseSpeed;          // Delay interval in milliseconds
int speedDecrement;     // Speed increment rate per points scored
int isGameOver;         // Flag indicating game state
int exitGameFlag = 0;   // Flag to exit program
int gameLoaded = 0;     // Flag indicating a load operation occurred
int quitToMenu = 0;     // Flag to skip Game Over when quitting manually
Direction dir;          // Current snake direction
int currentAttr = -1;   // Cache to optimize console color changes

// Function Prototypes
void initializeConsole();
void showMenu();
void setup();
void draw();
void input();
void logic();
int gameOver();
void pauseMenu();
void generateFood();
void saveGame();
int loadGame();
int readHighScore();
void writeHighScore(int hs);
void updateSpeedSettings();
void setColor(int color);
void setCursorPosition(int x, int y);

/**
 * Main function orchestrating the game cycles.
 */
int main() {
    // Seed random number generator with current system time
    srand((unsigned int)time(NULL));

    // Configure console properties
    initializeConsole();

    // Read the existing high score from file
    highScore = readHighScore();

    while (!exitGameFlag) {
        // Only show the main menu if we are not resuming a loaded game
        if (!gameLoaded) {
            showMenu();
            if (exitGameFlag) {
                break;
            }
        }

        int playAgain = 1;
        while (playAgain) {
            // Setup the board variables or skip if resuming a load
            if (!gameLoaded) {
                setup();
            } else {
                gameLoaded = 0; // Reset load flag for future cycles
            }

            // Clear the entire screen once before starting continuous drawing
            system("cls");

            // Main Active Game Loop
            while (!isGameOver) {
                draw();
                input();
                logic();

                // Speed calculation: Reduce Sleep delay as score increases
                int currentSpeed = baseSpeed - (score / 10) * speedDecrement;
                if (currentSpeed < 30) {
                    currentSpeed = 30; // Clamp minimum delay to prevent unplayable speeds
                }
                Sleep(currentSpeed);
            }

            // If player chose to quit manually during pause menu, skip Game Over screen
            if (quitToMenu) {
                quitToMenu = 0;
                playAgain = 0;
                system("cls");
            } else {
                // Display the Game Over screen and check if they want to restart
                int choice = gameOver();
                if (choice == 1) {
                    playAgain = 1;
                } else {
                    playAgain = 0;
                }
            }
        }
    }

    // Clean up console settings on program exit
    setColor(7);
    system("cls");
    printf("Thank you for playing the Snake Game!\n");
    return 0;
}

/**
 * Configures the Windows Command Prompt size, hides the blinking cursor, and sets the window title.
 */
void initializeConsole() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Hide cursor to prevent flickering
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // Set console dimensions (Width: 65 columns, Height: 28 rows)
    // This provides a comfortable fit for our 20x20 board + stats UI
    system("mode con: cols=65 lines=28");

    // Set window title
    SetConsoleTitle("Snake Game - College Mini Project");
}

/**
 * Renders the primary menu and processes configuration changes.
 */
void showMenu() {
    system("cls");
    while (1) {
        setCursorPosition(0, 0);
        setColor(COLOR_WALL);
        printf("\n");
        printf("  =====================================================\n");
        printf("  ||               S N A K E   G A M E                ||\n");
        printf("  =====================================================\n\n");

        setColor(COLOR_TEXT_PRIMARY);
        printf("  1. Start New Game\n");
        printf("  2. Load Saved Game\n");
        printf("  3. Set Difficulty (Current: ");
        
        // Print difficulty color-coded
        if (difficulty == 1) {
            setColor(10); // Green
            printf("Easy");
        } else if (difficulty == 2) {
            setColor(14); // Yellow
            printf("Medium");
        } else {
            setColor(12); // Red
            printf("Hard");
        }
        setColor(COLOR_TEXT_PRIMARY);
        printf(")\n");

        printf("  4. View High Score\n");
        printf("  5. Rules & Instructions\n");
        printf("  6. Exit Game\n\n");

        setColor(COLOR_TEXT_MUTED);
        printf("  Enter choice (1-6): ");

        char ch = _getch();
        if (ch == '1') {
            system("cls");
            return;
        } else if (ch == '2') {
            system("cls");
            if (loadGame()) {
                setColor(COLOR_SNAKE_HEAD);
                printf("\n  Game Loaded Successfully! Press any key to start playing...");
                _getch();
                system("cls");
                isGameOver = 0;
                gameLoaded = 1;
                return;
            } else {
                setColor(COLOR_FOOD);
                printf("\n  No saved game found! Press any key to return...");
                _getch();
                system("cls");
            }
        } else if (ch == '3') {
            // Cycle through difficulty levels: 1 -> 2 -> 3 -> 1
            difficulty++;
            if (difficulty > 3) {
                difficulty = 1;
            }
            updateSpeedSettings();
            system("cls");
        } else if (ch == '4') {
            system("cls");
            setColor(COLOR_ALERT);
            printf("\n  =====================================================\n");
            printf("  ||                   HIGH SCORE                      ||\n");
            printf("  =====================================================\n\n");
            setColor(COLOR_TEXT_PRIMARY);
            printf("  Current High Score: %d points\n\n", highScore);
            setColor(COLOR_TEXT_MUTED);
            printf("  Press any key to return to main menu...");
            _getch();
            system("cls");
        } else if (ch == '5') {
            system("cls");
            setColor(COLOR_SNAKE_HEAD);
            printf("\n  =====================================================\n");
            printf("  ||             INSTRUCTIONS & CONTROLS             ||\n");
            printf("  =====================================================\n\n");
            setColor(COLOR_TEXT_MUTED);
            printf("  * Control the snake using keyboard keys:\n");
            printf("      W = Move UP\n");
            printf("      A = Move LEFT\n");
            printf("      S = Move DOWN\n");
            printf("      D = Move RIGHT\n\n");
            printf("  * Eat the red food (*) to grow and earn points.\n");
            printf("  * Avoid hitting borders (#) and your own body.\n");
            printf("  * Starting speeds vary by difficulty:\n");
            printf("      - Easy: Slow speed, steady acceleration.\n");
            printf("      - Medium: Moderate speed, normal acceleration.\n");
            printf("      - Hard: High speed, aggressive acceleration.\n\n");
            printf("  * Press P during gameplay to PAUSE (where you can SAVE).\n\n");
            printf("  Press any key to return to main menu...");
            _getch();
            system("cls");
        } else if (ch == '6') {
            exitGameFlag = 1;
            return;
        }
    }
}

/**
 * Initializes and resets game coordinates, snake segments, score, and speeds.
 */
void setup() {
    isGameOver = 0;
    quitToMenu = 0;
    dir = STOP; // Freeze movement initially to let player prepare

    // Head starts in the center of the board
    snakeX[0] = WIDTH / 2;
    snakeY[0] = HEIGHT / 2;

    // Body segments start aligned to the left of the head
    snakeLength = 3;
    snakeX[1] = snakeX[0] - 1;
    snakeY[1] = snakeY[0];
    snakeX[2] = snakeX[0] - 2;
    snakeY[2] = snakeY[0];

    score = 0;
    highScore = readHighScore();
    
    // Update velocity scales
    updateSpeedSettings();

    // Spawn first food item
    generateFood();
}

/**
 * Handles console display output using optimized cursor placement to prevent screen flickering.
 */
void draw() {
    // Reset cursor position to top-left to redraw over existing buffer
    setCursorPosition(0, 0);

    // 1. Draw Top Border
    setColor(COLOR_WALL);
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n");

    // 2. Draw Grid Contents
    for (int i = 0; i < HEIGHT; i++) {
        setColor(COLOR_WALL);
        printf("#"); // Left wall border

        for (int j = 0; j < WIDTH; j++) {
            // Check for snake head
            if (j == snakeX[0] && i == snakeY[0]) {
                setColor(COLOR_SNAKE_HEAD);
                printf("O");
            } else {
                // Check if coordinate contains a snake body segment
                int isBody = 0;
                for (int k = 1; k < snakeLength; k++) {
                    if (snakeX[k] == j && snakeY[k] == i) {
                        isBody = 1;
                        break;
                    }
                }

                if (isBody) {
                    setColor(COLOR_SNAKE_BODY);
                    printf("o");
                } else if (j == foodX && i == foodY) {
                    setColor(COLOR_FOOD);
                    printf("*");
                } else {
                    printf(" ");
                }
            }
        }
        setColor(COLOR_WALL);
        printf("#\n"); // Right wall border
    }

    // 3. Draw Bottom Border
    setColor(COLOR_WALL);
    for (int i = 0; i < WIDTH + 2; i++) {
        printf("#");
    }
    printf("\n\n");

    // 4. Draw Scoreboard and HUD
    setColor(COLOR_TEXT_PRIMARY);
    printf("  Score: %-4d  High Score: %-4d  Difficulty: ", score, highScore);
    
    if (difficulty == 1) {
        setColor(10); // Green
        printf("Easy  \n");
    } else if (difficulty == 2) {
        setColor(14); // Yellow
        printf("Medium\n");
    } else {
        setColor(12); // Red
        printf("Hard  \n");
    }

    setColor(COLOR_TEXT_MUTED);
    printf("  Controls: [W/A/S/D] Move | [P] Pause Game\n");
}

/**
 * Checks keyboard buffer for input without halting execution.
 */
void input() {
    if (_kbhit()) {
        char key = _getch();
        switch (key) {
            case 'w':
            case 'W':
                if (dir != DOWN) {
                    dir = UP;
                }
                break;
            case 's':
            case 'S':
                if (dir != UP) {
                    dir = DOWN;
                }
                break;
            case 'a':
            case 'A':
                // Prevent reversing directly into the starting body if frozen
                if (dir != RIGHT && dir != STOP) {
                    dir = LEFT;
                }
                break;
            case 'd':
            case 'D':
                if (dir != LEFT) {
                    dir = RIGHT;
                }
                break;
            case 'p':
            case 'P':
                Beep(800, 50); // Small menu sound
                pauseMenu();
                break;
        }
    }
}

/**
 * Updates coordinates, detects food consumption, and processes game collisions.
 */
void logic() {
    // If game is frozen (dir == STOP), wait for first input
    if (dir == STOP) {
        return;
    }

    // Keep track of the tail segment before coordinate shifting
    int oldTailX = snakeX[snakeLength - 1];
    int oldTailY = snakeY[snakeLength - 1];

    // Shift coordinates of body segments forward
    for (int i = snakeLength - 1; i > 0; i--) {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    // Move snake head based on direction
    switch (dir) {
        case UP:
            snakeY[0]--;
            break;
        case DOWN:
            snakeY[0]++;
            break;
        case LEFT:
            snakeX[0]--;
            break;
        case RIGHT:
            snakeX[0]++;
            break;
        default:
            break;
    }

    // Collision Detection: Wall Boundaries
    if (snakeX[0] < 0 || snakeX[0] >= WIDTH || snakeY[0] < 0 || snakeY[0] >= HEIGHT) {
        isGameOver = 1;
        return;
    }

    // Collision Detection: Self-intersection
    for (int i = 1; i < snakeLength; i++) {
        if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i]) {
            isGameOver = 1;
            return;
        }
    }

    // Food Collision: Eating food
    if (snakeX[0] == foodX && snakeY[0] == foodY) {
        // Points awarded scale by difficulty
        int points = 10;
        if (difficulty == 2) {
            points = 15;
        } else if (difficulty == 3) {
            points = 20;
        }
        score += points;

        // Grow the snake (cap length at array boundary to prevent memory corruption)
        if (snakeLength < 100) {
            snakeX[snakeLength] = oldTailX;
            snakeY[snakeLength] = oldTailY;
            snakeLength++;
        }

        // Auditory feedback: high-pitched chirp
        Beep(1200, 80);

        // Respawn food inside bounds
        generateFood();
    }
}

/**
 * Displays game over screen, plays buzzer tone, updates high score if applicable, and handles restart options.
 */
int gameOver() {
    // Auditory feedback: low-pitched buzz
    Beep(400, 200);
    Beep(250, 400);

    system("cls");
    setColor(COLOR_FOOD); // Bright Red
    printf("\n\n");
    printf("  =====================================================\n");
    printf("  ||                  G A M E   O V E R                ||\n");
    printf("  =====================================================\n\n");

    setColor(COLOR_TEXT_PRIMARY);
    printf("  Your Score: %d points\n", score);

    int isNewHighScore = 0;
    if (score > highScore) {
        highScore = score;
        writeHighScore(highScore);
        isNewHighScore = 1;
    }

    printf("  High Score: %d points\n\n", highScore);

    if (isNewHighScore) {
        setColor(COLOR_SNAKE_HEAD); // Bright Green
        printf("  CONGRATULATIONS! You set a NEW HIGH SCORE!\n\n");
    }

    setColor(COLOR_TEXT_MUTED);
    printf("  1. Play Again\n");
    printf("  2. Back to Main Menu\n\n");
    printf("  Choose an option: ");

    while (1) {
        if (_kbhit()) {
            char choice = _getch();
            if (choice == '1') {
                system("cls");
                isGameOver = 0;
                return 1; // Signal main to restart game loop
            } else if (choice == '2') {
                system("cls");
                return 0; // Signal main to return to main menu
            }
        }
    }
}

/**
 * Pauses gameplay, displaying a sub-menu to resume, save progress, or return to the main menu.
 */
void pauseMenu() {
    system("cls");
    setColor(COLOR_ALERT);
    printf("\n\n");
    printf("  =====================================================\n");
    printf("  ||                    P A U S E D                  ||\n");
    printf("  =====================================================\n\n");

    setColor(COLOR_TEXT_PRIMARY);
    printf("  1. Resume Game\n");
    printf("  2. Save Game Progress\n");
    printf("  3. Load Game Progress\n");
    printf("  4. Quit to Main Menu\n\n");
    printf("  Choose an option: ");

    while (1) {
        if (_kbhit()) {
            char choice = _getch();
            if (choice == '1') {
                system("cls");
                return;
            } else if (choice == '2') {
                saveGame();
                setColor(COLOR_SNAKE_HEAD);
                printf("\n  Game progress saved! Press any key to resume...");
                _getch();
                system("cls");
                return;
            } else if (choice == '3') {
                if (loadGame()) {
                    setColor(COLOR_SNAKE_HEAD);
                    printf("\n  Game progress loaded successfully! Press any key to resume...");
                } else {
                    setColor(COLOR_FOOD);
                    printf("\n  Error: No saved progress file found! Press any key to resume...");
                }
                _getch();
                system("cls");
                return;
            } else if (choice == '4') {
                isGameOver = 1;
                quitToMenu = 1; // Signal skip of the Game Over layout
                system("cls");
                return;
            }
        }
    }
}

/**
 * Spawns food at coordinates that do not conflict with the snake head or body.
 */
void generateFood() {
    int valid = 0;
    while (!valid) {
        foodX = rand() % WIDTH;
        foodY = rand() % HEIGHT;

        valid = 1; // Assume location is correct

        // Walk through the snake to check coordinate conflicts
        for (int i = 0; i < snakeLength; i++) {
            if (snakeX[i] == foodX && snakeY[i] == foodY) {
                valid = 0; // Found a conflict; retry
                break;
            }
        }
    }
}

/**
 * Saves current game progress into a binary file.
 */
void saveGame() {
    FILE *file = fopen("savegame.dat", "wb");
    if (file == NULL) {
        return; // Silent failure on lock/permissions
    }

    SaveState state;
    state.snakeLength = snakeLength;
    for (int i = 0; i < snakeLength; i++) {
        state.snakeX[i] = snakeX[i];
        state.snakeY[i] = snakeY[i];
    }
    state.dir = (int)dir;
    state.foodX = foodX;
    state.foodY = foodY;
    state.score = score;
    state.difficulty = difficulty;

    fwrite(&state, sizeof(SaveState), 1, file);
    fclose(file);
}

/**
 * Loads game progress from a binary file. Returns 1 on success, 0 on failure.
 */
int loadGame() {
    FILE *file = fopen("savegame.dat", "rb");
    if (file == NULL) {
        return 0; // File does not exist
    }

    SaveState state;
    if (fread(&state, sizeof(SaveState), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    fclose(file);

    snakeLength = state.snakeLength;
    for (int i = 0; i < snakeLength; i++) {
        snakeX[i] = state.snakeX[i];
        snakeY[i] = state.snakeY[i];
    }
    dir = (Direction)state.dir;
    foodX = state.foodX;
    foodY = state.foodY;
    score = state.score;
    difficulty = state.difficulty;

    // Refresh core constants corresponding to the loaded difficulty level
    updateSpeedSettings();

    return 1;
}

/**
 * Reads the persistent high score. Returns 0 if high score file doesn't exist.
 */
int readHighScore() {
    FILE *file = fopen("highscore.txt", "r");
    int hs = 0;
    if (file != NULL) {
        if (fscanf(file, "%d", &hs) != 1) {
            hs = 0;
        }
        fclose(file);
    }
    return hs;
}

/**
 * Writes the new high score to highscore.txt.
 */
void writeHighScore(int hs) {
    FILE *file = fopen("highscore.txt", "w");
    if (file != NULL) {
        fprintf(file, "%d", hs);
        fclose(file);
    }
}

/**
 * Updates speed scaling factors depending on selected difficulty level.
 */
void updateSpeedSettings() {
    if (difficulty == 1) {
        baseSpeed = 180;
        speedDecrement = 5;
    } else if (difficulty == 2) {
        baseSpeed = 120;
        speedDecrement = 8;
    } else {
        baseSpeed = 70;
        speedDecrement = 12;
    }
}

/**
 * Interface with Windows Console API to modify text colors.
 */
void setColor(int color) {
    // Only call OS API when the attribute changes to optimize performance
    if (currentAttr != color) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(hConsole, color);
        currentAttr = color;
    }
}

/**
 * Interface with Windows Console API to set cursor position, avoiding screen clears.
 */
void setCursorPosition(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
