#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>
#include <ctype.h>

/**
 * === CONFIGURATION & CONSTANTS ===
 */
#define SCREEN_WIDTH 800                   // Width of game window
#define SCREEN_HEIGHT 600                  // Height of game window
#define GRID_SIZE 20                       // Size of one square 'cell' in pixels
#define WIDTH (SCREEN_WIDTH / GRID_SIZE)   // Grid columns
#define HEIGHT (SCREEN_HEIGHT / GRID_SIZE) // Grid rows
#define MAX_HIGH_SCORES 5                  // Number of top scores to track
#define MAX_NAME_LEN 12                    // Limit on player name length
#define CHAR_WIDTH 6                       // Character width in pixels (5 + 1 space)

// === MACRO DEFINITIONS ===

/**
 * Draws text centered horizontally on screen
 * Calculated based on: `(ScreenCenter) - ((LineLength * CharWidth * Scale) / 2)`
 */
#define DRAW_TEXT_CENTERED(ren, text, y, scale, color) \
    draw_text(ren, text, (SCREEN_WIDTH / 2) - ((strlen(text) * CHAR_WIDTH * scale) / 2), y, scale, color)

/**
 * Expand an RGBA SDL_Color struct `color`
 * into the expression `color.r, color.g, color.b, color.a`
 */
#define COLOR_RGBA(color) (color.r), (color.g), (color.b), (color.a)

/**
 * === BITMAP FONT DATA (5x5 pixels) ===
 * Each character is represented by 5 bytes.
 * Each byte's lower 5 bits represent a row of pixels.
 * This allows us to draw text without loading external font files.
 */
const unsigned char FONT[95][5] = {
    [' ' - 32] = {0x00, 0x00, 0x00, 0x00, 0x00},
    ['!' - 32] = {0x04, 0x04, 0x04, 0x00, 0x04},
    ['0' - 32] = {0x0E, 0x0A, 0x0A, 0x0A, 0x0E},
    ['1' - 32] = {0x04, 0x0C, 0x04, 0x04, 0x0E},
    ['2' - 32] = {0x0E, 0x02, 0x0E, 0x08, 0x0E},
    ['3' - 32] = {0x0E, 0x02, 0x0E, 0x02, 0x0E},
    ['4' - 32] = {0x0A, 0x0A, 0x0E, 0x02, 0x02},
    ['5' - 32] = {0x1E, 0x10, 0x1E, 0x02, 0x1E},
    ['6' - 32] = {0x0E, 0x10, 0x1E, 0x12, 0x0E},
    ['7' - 32] = {0x1E, 0x02, 0x04, 0x08, 0x08},
    ['8' - 32] = {0x0E, 0x12, 0x0E, 0x12, 0x0E},
    ['9' - 32] = {0x0E, 0x0A, 0x0E, 0x02, 0x0E},
    [':' - 32] = {0x00, 0x04, 0x00, 0x04, 0x00},
    ['A' - 32] = {0x04, 0x0A, 0x0E, 0x0A, 0x0A},
    ['B' - 32] = {0x1C, 0x12, 0x1C, 0x12, 0x1C},
    ['C' - 32] = {0x0E, 0x10, 0x10, 0x10, 0x0E},
    ['D' - 32] = {0x1C, 0x12, 0x12, 0x12, 0x1C},
    ['E' - 32] = {0x1E, 0x10, 0x1C, 0x10, 0x1E},
    ['F' - 32] = {0x1E, 0x10, 0x1C, 0x10, 0x10},
    ['G' - 32] = {0x0E, 0x10, 0x16, 0x12, 0x0E},
    ['H' - 32] = {0x12, 0x12, 0x1E, 0x12, 0x12},
    ['I' - 32] = {0x0E, 0x04, 0x04, 0x04, 0x0E},
    ['J' - 32] = {0x06, 0x02, 0x02, 0x12, 0x0C},
    ['K' - 32] = {0x12, 0x14, 0x18, 0x14, 0x12},
    ['L' - 32] = {0x10, 0x10, 0x10, 0x10, 0x1E},
    ['M' - 32] = {0x11, 0x1B, 0x15, 0x11, 0x11},
    ['N' - 32] = {0x11, 0x19, 0x15, 0x13, 0x11},
    ['O' - 32] = {0x0E, 0x11, 0x11, 0x11, 0x0E},
    ['P' - 32] = {0x1E, 0x11, 0x1E, 0x10, 0x10},
    ['Q' - 32] = {0x0E, 0x11, 0x11, 0x0D, 0x0F},
    ['R' - 32] = {0x1E, 0x11, 0x1E, 0x11, 0x11},
    ['S' - 32] = {0x0E, 0x10, 0x0E, 0x01, 0x0E},
    ['T' - 32] = {0x1F, 0x04, 0x04, 0x04, 0x04},
    ['U' - 32] = {0x11, 0x11, 0x11, 0x11, 0x0E},
    ['V' - 32] = {0x11, 0x11, 0x11, 0x0A, 0x04},
    ['W' - 32] = {0x11, 0x11, 0x15, 0x15, 0x0A},
    ['X' - 32] = {0x11, 0x0A, 0x04, 0x0A, 0x11},
    ['Y' - 32] = {0x11, 0x0A, 0x04, 0x04, 0x04},
    ['Z' - 32] = {0x1F, 0x02, 0x04, 0x08, 0x1F},
    ['-' - 32] = {0x00, 0x00, 0x0E, 0x00, 0x00},
    ['>' - 32] = {0x08, 0x04, 0x02, 0x04, 0x08},
    ['<' - 32] = {0x02, 0x04, 0x08, 0x04, 0x02},
    ['@' - 32] = {0x08, 0x0C, 0x0E, 0x0C, 0x08},
};

/**
 * === DATA STRUCTURES & ENUMS ===
 */

// Controls what logic/rendering is currently active
typedef enum
{
    STATE_MENU,    // Settings and start screen
    STATE_PLAYING, // Active gameplay
    STATE_PAUSED,  // Game frozen
    STATE_NAMING,  // Entering name for high score
    STATE_GAMEOVER // Leaderboard display
} GameState;

typedef enum
{
    SPEED_SLOW,
    SPEED_NORMAL,
    SPEED_FAST
} GameSpeed;

// Different level designs
typedef enum
{
    LEVEL_CLASSIC, // Walls around the edges
    LEVEL_WRAP     // Screen wrap, no walls
} LevelType;

// Simple coordinate structure
typedef struct
{
    int x, y;
} Point;

/** A representation of snake state
 *  Body is an array of coordinates
 */
typedef struct
{
    Point body[WIDTH * HEIGHT]; // Max size is total grid area
    int length;
    Point dir; // Velocity vector (e.g., {1, 0} for Right)
} Snake;

typedef struct
{
    char name[MAX_NAME_LEN];
    int score;
} HighScore;

/**
 * === GLOBAL STATE ===
 */
Snake snake;
Point food;
int score = 0;
HighScore leaderboard[MAX_HIGH_SCORES];
GameState currentState = STATE_MENU;
GameSpeed currentSpeedSetting = SPEED_NORMAL;
LevelType currentLevelSetting = LEVEL_CLASSIC;
char currentPlayerName[MAX_NAME_LEN] = "";
bool running = true;
int menuRow = 0; // Tracking for the menu selection cursor

/**
 * === PERSISTENCE LOGIC ===
 * Handles reading/writing the leaderboard to 'scores.dat'
 */

// Load scores from file or initialize with empty slots
void load_scores()
{
    FILE *f = fopen("scores.dat", "rb");
    if (f)
    {
        fread(leaderboard, sizeof(HighScore), MAX_HIGH_SCORES, f);
        fclose(f);
    }
    else
    {
        for (int i = 0; i < MAX_HIGH_SCORES; i++)
        {
            strcpy(leaderboard[i].name, "EMPTY");
            leaderboard[i].score = 0;
        }
    }
}

// Write the current leaderboard array to disk
void save_scores()
{
    FILE *f = fopen("scores.dat", "wb");
    if (f)
    {
        fwrite(leaderboard, sizeof(HighScore), MAX_HIGH_SCORES, f);
        fclose(f);
    }
}

// Insert a new score into the top 5 if it qualifies
void add_score(const char *name, int s)
{
    for (int i = 0; i < MAX_HIGH_SCORES; i++)
    {
        if (s > leaderboard[i].score)
        {
            // Shift lower scores down
            for (int j = MAX_HIGH_SCORES - 1; j > i; j--)
                leaderboard[j] = leaderboard[j - 1];
            leaderboard[i].score = s;
            strncpy(leaderboard[i].name, name, MAX_NAME_LEN - 1);
            save_scores();
            break;
        }
    }
}

/**
 * === RENDERING HELPERS ===
 */

// Custom function to draw text using the FONT bitmap array
void draw_text(SDL_Renderer *ren, const char *text, int x, int y, int scale, SDL_Color color)
{
    SDL_SetRenderDrawColor(ren, COLOR_RGBA(color));
    int cursorX = x; // Track horizontal position of writing cursor
    for (int i = 0; text[i] != '\0'; i++)
    {
        char c = toupper(text[i]);
        if (c < 32 || c > 126)
            c = ' '; // Fallback for unknown chars

        int idx = c - 32;
        // Loop through the 5x5 bitmap
        for (int row = 0; row < 5; row++)
        {
            for (int col = 0; col < 5; col++)
            {
                /**
                 * Check whether the pixel at column `col` of glyph `idx` row `row` is set.
                 *
                 * Boolean expression breakdown:
                 *  - FONT[idx][row] is treated as a bitmask of horizontal pixels (bits 4..0).
                 *  - Right-shift by (4 - col) to move the target bit into bit 0.
                 *  - Bitwise-AND with 1 extracts that bit, yielding 1 if set, 0 otherwise.
                 *
                 * Note: Assumes col ranges 0..4 so col=0 corresponds to the most-significant bit (bit 4).
                 */
                if ((FONT[idx][row] >> (4 - col)) & 1)
                {
                    /**
                     * Define pixel rectangle scaled appropriately
                     * First two numbers are position, last two are size
                     */
                    SDL_Rect pixel = {cursorX + col * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(ren, &pixel);
                }
            }
        }
        cursorX += CHAR_WIDTH * scale; // Move cursor for next character
    }
}

/**
 * === GAMEPLAY MECHANICS ===
 */

// Randomize food position, avoiding walls if in Classic mode
// avoid spawning food on top of the snake
void spawn_food()
{
    // If the board is full (very unlikely), avoid infinite loop
    if (snake.length >= WIDTH * HEIGHT)
    {
        food.x = -1;
        food.y = -1;
        return;
    }

    int x, y, occupied;
    do
    {
        // Generate random coordinates within valid area
        if (currentLevelSetting == LEVEL_CLASSIC)
        {
            x = 1 + (rand() % (WIDTH - 2));
            y = 1 + (rand() % (HEIGHT - 2));
        }
        else
        {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        }

        // Check for collisions with snake
        occupied = 0;
        for (int i = 0; i < snake.length; i++)
        {
            if (snake.body[i].x == x && snake.body[i].y == y)
            {
                occupied = 1;
                break;
            }
        }
    } while (occupied);

    food.x = x;
    food.y = y;
}

// Set initial snake position, length, and direction
void init_game()
{
    score = 0;
    snake.length = 4;
    Point start = {WIDTH / 2, HEIGHT / 2};
    for (int i = 0; i < snake.length; i++)
        snake.body[i] = (Point){start.x - i, start.y};
    snake.dir = (Point){1, 0};
    spawn_food();
}

// Returns frame delay in ms based on difficulty
int get_delay()
{
    switch (currentSpeedSetting)
    {
    case SPEED_SLOW:
        return 150;
    case SPEED_NORMAL:
        return 100;
    case SPEED_FAST:
        return 50;
    default:
        return 100;
    }
}

/**
 * === INPUT HANDLING ===
 */
void handle_input()
{
    SDL_Event event;

    while (SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
            running = false;

        if (event.type == SDL_KEYDOWN)
        {
            SDL_Keycode key = event.key.keysym.sym;

            // MENU INPUT: Navigate settings
            if (currentState == STATE_MENU)
            {
                if (key == SDLK_RETURN)
                {
                    init_game();
                    currentState = STATE_PLAYING;
                }
                else if (key == SDLK_UP || key == SDLK_w)
                    menuRow = 0;
                else if (key == SDLK_DOWN || key == SDLK_s)
                    menuRow = 1;
                else if (key == SDLK_RIGHT || key == SDLK_d)
                {
                    if (menuRow == 0 && currentSpeedSetting < SPEED_FAST)
                        currentSpeedSetting++;
                    else if (menuRow == 1 && currentLevelSetting < LEVEL_WRAP)
                        currentLevelSetting++;
                }
                else if (key == SDLK_LEFT || key == SDLK_a)
                {
                    if (menuRow == 0 && currentSpeedSetting > SPEED_SLOW)
                        currentSpeedSetting--;
                    else if (menuRow == 1 && currentLevelSetting > LEVEL_CLASSIC)
                        currentLevelSetting--;
                }
            }
            // PLAYING/PAUSED INPUT: Snake direction
            else if (currentState == STATE_PLAYING || currentState == STATE_PAUSED)
            {
                if (key == SDLK_p || key == SDLK_SPACE)
                {
                    currentState = (currentState == STATE_PLAYING) ? STATE_PAUSED : STATE_PLAYING;
                    return;
                }
                if (currentState == STATE_PLAYING)
                {
                    switch (key)
                    {
                    case SDLK_UP:
                    case SDLK_w:
                        if (snake.dir.y == 0)
                            snake.dir = (Point){0, -1};
                        break;
                    case SDLK_DOWN:
                    case SDLK_s:
                        if (snake.dir.y == 0)
                            snake.dir = (Point){0, 1};
                        break;
                    case SDLK_LEFT:
                    case SDLK_a:
                        if (snake.dir.x == 0)
                            snake.dir = (Point){-1, 0};
                        break;
                    case SDLK_RIGHT:
                    case SDLK_d:
                        if (snake.dir.x == 0)
                            snake.dir = (Point){1, 0};
                        break;
                    }
                }
            }
            // NAMING INPUT: Typing name for leaderboard
            else if (currentState == STATE_NAMING)
            {
                if (key >= SDLK_a && key <= SDLK_z && strlen(currentPlayerName) < MAX_NAME_LEN - 1)
                {
                    int len = strlen(currentPlayerName);
                    currentPlayerName[len] = (char)('A' + (key - SDLK_a));
                    currentPlayerName[len + 1] = '\0';
                }
                else if (key == SDLK_BACKSPACE && strlen(currentPlayerName) > 0)
                {
                    currentPlayerName[strlen(currentPlayerName) - 1] = '\0';
                }
                else if (key == SDLK_RETURN && strlen(currentPlayerName) > 0)
                {
                    add_score(currentPlayerName, score);
                    currentState = STATE_GAMEOVER;
                }
            }
            // GAMEOVER INPUT: Return to menu
            else if (currentState == STATE_GAMEOVER)
            {
                if (key == SDLK_RETURN)
                    currentState = STATE_MENU;
            }
        }
    }
}

/**
 * === GAME UPDATE LOGIC ===
 */
void update()
{
    if (currentState != STATE_PLAYING)
        return;

    // Calculate next head position
    Point head = {snake.body[0].x + snake.dir.x, snake.body[0].y + snake.dir.y};

    // I. Boundary Check
    if (currentLevelSetting == LEVEL_CLASSIC)
    { // Wall collision
        if (head.x <= 0 || head.x >= WIDTH - 1 || head.y <= 0 || head.y >= HEIGHT - 1)
        {
            currentState = (score > leaderboard[MAX_HIGH_SCORES - 1].score) ? STATE_NAMING : STATE_GAMEOVER;
            return;
        }
    }
    else
    { // Wrap to the oppisite edge of the screen
        if (head.x < 0)
            head.x = WIDTH - 1;
        else if (head.x >= WIDTH)
            head.x = 0;
        if (head.y < 0)
            head.y = HEIGHT - 1;
        else if (head.y >= HEIGHT)
            head.y = 0;
    }

    // II. Self-Collision Check
    for (int i = 0; i < snake.length; i++)
    {
        if (snake.body[i].x == head.x && snake.body[i].y == head.y)
        {
            currentState = (score > leaderboard[MAX_HIGH_SCORES - 1].score) ? STATE_NAMING : STATE_GAMEOVER;
            return;
        }
    }

    // III. Food Collision Check
    if (head.x == food.x && head.y == food.y)
    {
        score += 10;
        snake.length++; // Snake grows!
        spawn_food();
    }

    // IV. Movement Logic: Shift body segments forward
    for (int i = snake.length - 1; i > 0; i--)
        snake.body[i] = snake.body[i - 1];
    snake.body[0] = head;
}

/**
 * === RENDERING ===
 */
void render(SDL_Renderer *ren)
{
    SDL_Color
        gold = {255, 215, 0, 255},
        white = {255, 255, 255, 255},
        red = {255, 50, 50, 255},
        grey = {100, 100, 100, 255},
        black = {15, 15, 15, 255};

    // Clear Screen
    SDL_SetRenderDrawColor(ren, COLOR_RGBA(black));
    SDL_RenderClear(ren);

    if (currentState == STATE_MENU)
    {
        DRAW_TEXT_CENTERED(ren, "SNAKE DELUXE", 100, 8, gold);

        // Settings UI

        // SPEED OPTION
        // Display an arrow if menuRow is 0, else space
        draw_text(ren, (menuRow == 0 ? "@ SPEED:" : "  SPEED:"), 220, 250, 2, (menuRow == 0 ? white : grey));
        char speedStr[16];
        switch (currentSpeedSetting)
        {
        case SPEED_SLOW:
            strcpy(speedStr, "   SLOW  >");
            break;
        case SPEED_NORMAL:
            strcpy(speedStr, "< NORMAL >");
            break;
        case SPEED_FAST:
            strcpy(speedStr, "< FAST  ");
            break;
        }
        draw_text(ren, speedStr, 400, 250, 2, (menuRow == 0 ? gold : grey));

        // LEVEL OPTION
        // Display an arrow if menuRow is 1, else space
        draw_text(ren, (menuRow == 1 ? "@ LEVEL:" : "  LEVEL:"), 220, 300, 2, (menuRow == 1 ? white : grey));
        char levelStr[16];
        switch (currentLevelSetting)
        {
        case LEVEL_CLASSIC:
            strcpy(levelStr, " CLASSIC >");
            break;
        case LEVEL_WRAP:
            strcpy(levelStr, "< WRAP   ");
            break;
        }
        draw_text(ren, levelStr, 400, 300, 2, (menuRow == 1 ? gold : grey));

        DRAW_TEXT_CENTERED(ren, "PRESS ENTER TO START", 420, 3, white);
        DRAW_TEXT_CENTERED(ren, "BY ALLIE72PHE", 550, 2, grey);
    }
    else if (currentState == STATE_PLAYING || currentState == STATE_PAUSED)
    {
        // Draw Classic Border
        if (currentLevelSetting == LEVEL_CLASSIC)
        {
            // DRAW BLOCKY YELLOW WALLS
            // render individual blocks with some padding to separate them visually
            SDL_SetRenderDrawColor(ren, COLOR_RGBA(gold));

            // Top and Bottom walls
            for (int x = 0; x < WIDTH; x++)
            {
                // Top block
                SDL_Rect topWall = {x * GRID_SIZE + 1, 0 + 1, GRID_SIZE - 2, GRID_SIZE - 2};
                // Bottom block
                SDL_Rect botWall = {x * GRID_SIZE + 1, (HEIGHT - 1) * GRID_SIZE + 1, GRID_SIZE - 2, GRID_SIZE - 2};

                SDL_RenderFillRect(ren, &topWall);
                SDL_RenderFillRect(ren, &botWall);
            }

            // Left and Right walls
            for (int y = 0; y < HEIGHT; y++)
            {
                // Left block
                SDL_Rect leftWall = {0 + 1, y * GRID_SIZE + 1, GRID_SIZE - 2, GRID_SIZE - 2};
                // Right block
                SDL_Rect rightWall = {
                    (WIDTH - 1) * GRID_SIZE + 1,
                    y * GRID_SIZE + 1,
                    GRID_SIZE - 2,
                    GRID_SIZE - 2};

                SDL_RenderFillRect(ren, &leftWall);
                SDL_RenderFillRect(ren, &rightWall);
            }
        }

        // Draw Food (Red square)
        SDL_SetRenderDrawColor(ren, COLOR_RGBA(red));
        SDL_Rect f = {food.x * GRID_SIZE + 3, food.y * GRID_SIZE + 3, GRID_SIZE - 6, GRID_SIZE - 6};
        SDL_RenderFillRect(ren, &f);

        // Draw Snake (Head is lighter green, body is darker)
        for (int i = 0; i < snake.length; i++)
        {
            SDL_SetRenderDrawColor(ren, i == 0 ? 100 : 40, 255, i == 0 ? 100 : 40, 255);
            SDL_Rect s = {
                snake.body[i].x * GRID_SIZE + 1,
                snake.body[i].y * GRID_SIZE + 1,
                GRID_SIZE - 2,
                GRID_SIZE - 2};
            SDL_RenderFillRect(ren, &s);
        }

        // HUD: Score
        char scoreText[32];
        sprintf(scoreText, "SCORE: %d", score);
        draw_text(ren, scoreText, 25, 25, 2, white);

        if (currentState == STATE_PAUSED)
            DRAW_TEXT_CENTERED(ren, "PAUSED", 260, 6, white);
    }
    else if (currentState == STATE_NAMING)
    {
        DRAW_TEXT_CENTERED(ren, "NEW HIGH SCORE!", 150, 6, gold);
        DRAW_TEXT_CENTERED(ren, "ENTER NAME:", 250, 3, white);
        draw_text(ren, currentPlayerName, 320, 320, 5, white);
        draw_text(ren, "_", 320 + (strlen(currentPlayerName) * 30), 320, 5, white);
    }
    else if (currentState == STATE_GAMEOVER)
    {
        DRAW_TEXT_CENTERED(ren, "GAME OVER", 80, 8, red);
        DRAW_TEXT_CENTERED(ren, "LEADERBOARD", 200, 3, gold);
        for (int i = 0; i < MAX_HIGH_SCORES; i++)
        {
            char entry[64];
            sprintf(entry, "%d. %-10s %d", i + 1, leaderboard[i].name, leaderboard[i].score);
            draw_text(ren, entry, 250, 260 + (i * 40), 3, white);
        }
        DRAW_TEXT_CENTERED(ren, "PRESS ENTER FOR MENU", 520, 2, white);
    }

    SDL_RenderPresent(ren);
}

/**
 * === AI DECISION LOGIC ===
 */
void ai_decide_move() {
    if (currentState != STATE_PLAYING) return;

    Point head = snake.body[0];
    // Point best_dir = snake.dir;
    
    // Number One Priority: Move toward food
    int dx = food.x - head.x;
    int dy = food.y - head.y;

    Point choices[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    int scores[4] = {-100, -100, -100, -100};

    for (int i = 0; i < 4; i++) {
        // Prevent 180 degree turns
        if (choices[i].x == -snake.dir.x && choices[i].y == -snake.dir.y) continue;

        Point next = {head.x + choices[i].x, head.y + choices[i].y};

        // Safety Check: Avoid Walls (Classic)
        if (currentLevelSetting == LEVEL_CLASSIC) {
            if (next.x <= 0 || next.x >= WIDTH - 1 || next.y <= 0 || next.y >= HEIGHT - 1) continue;
        } else {
            if (next.x < 0) next.x = WIDTH - 1; else if (next.x >= WIDTH) next.x = 0;
            if (next.y < 0) next.y = HEIGHT - 1; else if (next.y >= HEIGHT) next.y = 0;
        }

        // Safety Check: Avoid Self
        bool self_collision = false;
        for (int j = 0; j < snake.length - 1; j++) {
            if (snake.body[j].x == next.x && snake.body[j].y == next.y) {
                self_collision = true;
                break;
            }
        }
        if (self_collision) continue;

        // Scoring: How much closer does this get us to food?
        scores[i] = 0;
        if (choices[i].x != 0 && ((choices[i].x > 0) == (dx > 0)) && dx != 0) scores[i] += 10;
        if (choices[i].y != 0 && ((choices[i].y > 0) == (dy > 0)) && dy != 0) scores[i] += 10;
        
        // Bonus for aligning with the larger gap
        if (abs(dx) > abs(dy) && choices[i].x != 0) scores[i] += 5;
        if (abs(dy) > abs(dx) && choices[i].y != 0) scores[i] += 5;
    }

    int max_score = -500;
    int best_idx = -1;
    for (int i = 0; i < 4; i++) {
        if (scores[i] > max_score) {
            max_score = scores[i];
            best_idx = i;
        }
    }

    if (best_idx != -1) {
        snake.dir = choices[best_idx];
    }
}

int main(int argc, char *argv[])
{
    srand((unsigned int)time(NULL)); // Seed for random food placement
    load_scores();                   // Initialize leaderboard

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
        return 1;

    SDL_Window *win = SDL_CreateWindow(
        "Snake Deluxe",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        0);
    SDL_Renderer *ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);

    bool autoplay = argc > 1 && strcmp(argv[1], "--autoplay") == 0;

    // THE GAME LOOP
    while (running)
    {
        if (currentState == STATE_PLAYING && autoplay)
            ai_decide_move(); // Bot player decides next move
        handle_input();
        update();
        render(ren);
        SDL_Delay(get_delay()); // Control game speed
    }

    // CLEANUP
    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}