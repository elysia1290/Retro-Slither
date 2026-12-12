
#include "raylib.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>

using namespace std;

// ==========================================
// STRUCTURES
// ==========================================

struct Point {
    int x;
    int y;
};

enum GameState {
    MENU,
    PLAYING,
    GAME_OVER,
    WIN
};

// ==========================================
// FUNCTION DECLARATIONS
// ==========================================

char** createMap(int width, int height);
void freeMap(char** map, int height);

void initializeMap(char** map, int width, int height);
void placeObstacles(char** map, int width, int height);
void placeFood(char** map, int width, int height);

void startGame(
    char**& map,
    Point*& snake,
    int& width,
    int& height,
    int& length,
    int& score,
    int& lives,
    int& foodCount,
    int& directionX,
    int& directionY,
    float& moveDelay,
    float& speedTimer
);

bool isSnakePosition(Point* snake, int length, int x, int y);
bool isValidPosition(char** map, int width, int height, int x, int y);

void moveSnake(
    char** map,
    int width,
    int height,
    Point* snake,
    int& length,
    int& score,
    int& lives,
    int& foodCount,
    int& directionX,
    int& directionY,
    float& moveDelay,
    float& speedTimer,
    GameState& state
);

void drawGame(
    char** map,
    int width,
    int height,
    Point* snake,
    int length,
    int score,
    int lives,
    int foodCount,
    float speedTimer
);

void drawMenu(string widthInput, string heightInput, bool editingWidth);
void cleanupGame(char**& map, Point*& snake, int height);

// ==========================================
// MAIN
// ==========================================

int main() {
    const int SCREEN_WIDTH = 1000;
    const int SCREEN_HEIGHT = 750;

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Retro-Slither");
    SetTargetFPS(60);

    srand((unsigned int)time(NULL));

    GameState state = MENU;

    string widthInput = "20";
    string heightInput = "15";

    bool editingWidth = true;

    int width = 20;
    int height = 15;

    char** map = nullptr;
    Point* snake = nullptr;

    int length = 3;
    int score = 0;
    int lives = 1;
    int foodCount = 0;

    int directionX = 1;
    int directionY = 0;

    float moveDelay = 0.18f;
    float speedTimer = 0.0f;
    float moveTimer = 0.0f;

    while (!WindowShouldClose()) {

        // ==================================
        // MENU
        // ==================================

        if (state == MENU) {

            if (IsKeyPressed(KEY_TAB)) {
                editingWidth = !editingWidth;
            }

            if (IsKeyPressed(KEY_BACKSPACE)) {
                if (editingWidth && !widthInput.empty()) {
                    widthInput.pop_back();
                }
                else if (!editingWidth && !heightInput.empty()) {
                    heightInput.pop_back();
                }
            }

            int key = GetCharPressed();

            while (key > 0) {
                if (key >= '0' && key <= '9') {
                    if (editingWidth && widthInput.length() < 2) {
                        widthInput += (char)key;
                    }
                    else if (!editingWidth && heightInput.length() < 2) {
                        heightInput += (char)key;
                    }
                }

                key = GetCharPressed();
            }

            if (IsKeyPressed(KEY_ENTER)) {

                if (!widthInput.empty() && !heightInput.empty()) {

                    width = stoi(widthInput);
                    height = stoi(heightInput);

                    if (width >= 5 && width <= 30 &&
                        height >= 5 && height <= 20) {

                        startGame(
                            map, snake,
                            width, height,
                            length, score, lives, foodCount,
                            directionX, directionY,
                            moveDelay, speedTimer
                        );

                        moveTimer = 0.0f;
                        state = PLAYING;
                    }
                }
            }
        }

        // ==================================
        // GAMEPLAY
        // ==================================

        else if (state == PLAYING) {

            // Change direction using WASD

            if (IsKeyPressed(KEY_W) && directionY != 1) {
                directionX = 0;
                directionY = -1;
            }

            if (IsKeyPressed(KEY_S) && directionY != -1) {
                directionX = 0;
                directionY = 1;
            }

            if (IsKeyPressed(KEY_A) && directionX != 1) {
                directionX = -1;
                directionY = 0;
            }

            if (IsKeyPressed(KEY_D) && directionX != -1) {
                directionX = 1;
                directionY = 0;
            }

            if (IsKeyPressed(KEY_ESCAPE)) {
                state = GAME_OVER;
            }

            float deltaTime = GetFrameTime();

            if (speedTimer > 0.0f) {
                speedTimer -= deltaTime;

                if (speedTimer <= 0.0f) {
                    moveDelay = 0.18f;
                    speedTimer = 0.0f;
                }
            }

            moveTimer += deltaTime;

            if (moveTimer >= moveDelay) {

                moveSnake(
                    map, width, height,
                    snake, length,
                    score, lives, foodCount,
                    directionX, directionY,
                    moveDelay, speedTimer,
                    state
                );

                moveTimer = 0.0f;
            }
        }

        // ==================================
        // DRAWING
        // ==================================

        BeginDrawing();

        ClearBackground(Color{15, 15, 35, 255});

        if (state == MENU) {
            drawMenu(widthInput, heightInput, editingWidth);
        }

        else if (state == PLAYING) {
            drawGame(
                map, width, height,
                snake, length,
                score, lives, foodCount,
                speedTimer
            );
        }

        else if (state == GAME_OVER) {

            DrawText(
                "GAME OVER",
                350, 250, 50, RED
            );

            DrawText(
                TextFormat("Final Score: %d", score),
                390, 330, 25, RAYWHITE
            );

            DrawText(
                "Press ENTER to play again",
                330, 410, 22, SKYBLUE
            );

            DrawText(
                "Press Q to quit",
                400, 450, 22, LIGHTGRAY
            );

            if (IsKeyPressed(KEY_ENTER)) {
                cleanupGame(map, snake, height);
                state = MENU;
            }

            if (IsKeyPressed(KEY_Q)) {
                break;
            }
        }

        else if (state == WIN) {

            DrawText(
                "YOU WIN!",
                390, 250, 50, GREEN
            );

            DrawText(
                TextFormat("Final Score: %d", score),
                390, 330, 25, RAYWHITE
            );

            DrawText(
                "Press ENTER to play again",
                330, 410, 22, SKYBLUE
            );

            DrawText(
                "Press Q to quit",
                400, 450, 22, LIGHTGRAY
            );

            if (IsKeyPressed(KEY_ENTER)) {
                cleanupGame(map, snake, height);
                state = MENU;
            }

            if (IsKeyPressed(KEY_Q)) {
                break;
            }
        }

        EndDrawing();
    }

    cleanupGame(map, snake, height);

    CloseWindow();

    return 0;
}

// ==========================================
// CREATE AND FREE MAP
// ==========================================

char** createMap(int width, int height) {

    char** map = new char*[height];

    for (int y = 0; y < height; y++) {
        map[y] = new char[width];
    }

    return map;
}

void freeMap(char** map, int height) {

    if (map == nullptr) {
        return;
    }

    for (int y = 0; y < height; y++) {
        delete[] map[y];
    }

    delete[] map;
}

// ==========================================
// INITIALIZE MAP
// ==========================================

void initializeMap(char** map, int width, int height) {

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            map[y][x] = '.';
        }
    }
}

// ==========================================
// PLACE RANDOM OBSTACLES
// ==========================================

void placeObstacles(char** map, int width, int height) {

    int obstacleCount = (width * height) / 12;

    int centerX = width / 2;
    int centerY = height / 2;

    for (int i = 0; i < obstacleCount; i++) {

        int x = rand() % width;
        int y = rand() % height;

        // Keep the starting area clear.

        bool nearStartingArea =
            (abs(x - centerX) <= 2 &&
             abs(y - centerY) <= 1);

        if (map[y][x] == '.' && !nearStartingArea) {
            map[y][x] = '#';
        }
    }
}

// ==========================================
// PLACE RANDOM FOOD
// ==========================================

void placeFood(char** map, int width, int height) {

    // F = Normal Food
    // S = Speed Booster
    // R = Size Reducer
    // L = Extra Life

    int emptyCount = 0;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (map[y][x] == '.') {
                emptyCount++;
            }
        }
    }

    if (emptyCount == 0) {
        return;
    }

    int x, y;

    do {
        x = rand() % width;
        y = rand() % height;
    } while (map[y][x] != '.');

    int randomType = rand() % 100;

    if (randomType < 65) {
        map[y][x] = 'F';
    }
    else if (randomType < 77) {
        map[y][x] = 'S';
    }
    else if (randomType < 89) {
        map[y][x] = 'R';
    }
    else {
        map[y][x] = 'L';
    }
}

// ==========================================
// START GAME
// ==========================================

void startGame(
    char**& map,
    Point*& snake,
    int& width,
    int& height,
    int& length,
    int& score,
    int& lives,
    int& foodCount,
    int& directionX,
    int& directionY,
    float& moveDelay,
    float& speedTimer
) {

    cleanupGame(map, snake, height);

    map = createMap(width, height);

    initializeMap(map, width, height);

    placeObstacles(map, width, height);

    int capacity = width * height;

    snake = new Point[capacity];

    length = 3;

    int centerX = width / 2;
    int centerY = height / 2;

    for (int i = 0; i < length; i++) {
        snake[i].x = centerX - i;
        snake[i].y = centerY;
    }

    score = 0;
    lives = 1;
    foodCount = 0;

    directionX = 1;
    directionY = 0;

    moveDelay = 0.18f;
    speedTimer = 0.0f;

    placeFood(map, width, height);
}

// ==========================================
// CHECK SNAKE POSITION
// ==========================================

bool isSnakePosition(
    Point* snake,
    int length,
    int x,
    int y
) {

    for (int i = 0; i < length; i++) {

        if (snake[i].x == x && snake[i].y == y) {
            return true;
        }
    }

    return false;
}

// ==========================================
// CHECK VALID POSITION
// ==========================================

bool isValidPosition(
    char** map,
    int width,
    int height,
    int x,
    int y
) {

    if (x < 0 || x >= width ||
        y < 0 || y >= height) {
        return false;
    }

    if (map[y][x] == '#') {
        return false;
    }

    return true;
}

// ==========================================
// MOVE SNAKE AND HANDLE BOOSTERS
// ==========================================

void moveSnake(
    char** map,
    int width,
    int height,
    Point* snake,
    int& length,
    int& score,
    int& lives,
    int& foodCount,
    int& directionX,
    int& directionY,
    float& moveDelay,
    float& speedTimer,
    GameState& state
) {

    int newX = snake[0].x + directionX;
    int newY = snake[0].y + directionY;

    // Check wall and obstacle collision.

    if (!isValidPosition(map, width, height, newX, newY)) {

        if (lives > 0) {
            lives--;

            int centerX = width / 2;
            int centerY = height / 2;

            length = 3;

            for (int i = 0; i < length; i++) {
                snake[i].x = centerX - i;
                snake[i].y = centerY;
            }

            directionX = 1;
            directionY = 0;

            return;
        }

        state = GAME_OVER;
        return;
    }

    char item = map[newY][newX];

    bool growing = (item != '.' && item != '#');

    // Check collision with the snake body.
    // The tail can move away if the snake is not growing.

    int bodyLimit = growing ? length : length - 1;

    for (int i = 0; i < bodyLimit; i++) {

        if (snake[i].x == newX &&
            snake[i].y == newY) {

            if (lives > 0) {
                lives--;

                int centerX = width / 2;
                int centerY = height / 2;

                length = 3;

                for (int j = 0; j < length; j++) {
                    snake[j].x = centerX - j;
                    snake[j].y = centerY;
                }

                directionX = 1;
                directionY = 0;

                return;
            }

            state = GAME_OVER;
            return;
        }
    }

    // Move the snake body.

    if (growing && item != 'R') {
        length++;
    }

    for (int i = length - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    snake[0].x = newX;
    snake[0].y = newY;

    // Handle food and boosters.

    if (item != '.') {

        map[newY][newX] = '.';

        score += 10;
        foodCount++;

        if (item == 'F') {
            // Normal food: snake grows by one.
        }

        else if (item == 'S') {
            // Speed Booster: faster for 5 seconds.

            moveDelay = 0.08f;
            speedTimer = 5.0f;
        }

        else if (item == 'R') {
            // Size Reducer: remove up to 3 segments.

            length = max(3, length - 3);
        }

        else if (item == 'L') {
            // Extra Life.

            lives++;
        }

        // Win after collecting 10 food items.

        if (foodCount >= 10) {
            state = WIN;
            return;
        }

        placeFood(map, width, height);
    }
}

// ==========================================
// DRAW GAME
// ==========================================

void drawGame(
    char** map,
    int width,
    int height,
    Point* snake,
    int length,
    int score,
    int lives,
    int foodCount,
    float speedTimer
) {

    const int CELL_SIZE = 25;

    int startX = (1000 - width * CELL_SIZE) / 2;
    int startY = 125;

    DrawText("RETRO-SLITHER", 360, 20, 35, SKYBLUE);

    DrawText(
        TextFormat("Score: %d", score),
        50, 75, 22, RAYWHITE
    );

    DrawText(
        TextFormat("Length: %d", length),
        250, 75, 22, RAYWHITE
    );

    DrawText(
        TextFormat("Lives: %d", lives),
        450, 75, 22, RAYWHITE
    );

    DrawText(
        TextFormat("Food: %d / 10", foodCount),
        650, 75, 22, RAYWHITE
    );

    // Draw map cells.

    for (int y = 0; y < height; y++) {

        for (int x = 0; x < width; x++) {

            int px = startX + x * CELL_SIZE;
            int py = startY + y * CELL_SIZE;

            Color cellColor = Color{30, 30, 55, 255};

            if (map[y][x] == '#') {
                cellColor = GRAY;
            }

            else if (map[y][x] == 'F') {
                cellColor = RED;
            }

            else if (map[y][x] == 'S') {
                cellColor = SKYBLUE;
            }

            else if (map[y][x] == 'R') {
                cellColor = PURPLE;
            }

            else if (map[y][x] == 'L') {
                cellColor = GOLD;
            }

            DrawRectangle(
                px, py,
                CELL_SIZE - 1, CELL_SIZE - 1,
                cellColor
            );
        }
    }

    // Draw snake body.

    for (int i = 0; i < length; i++) {

        int px = startX + snake[i].x * CELL_SIZE;
        int py = startY + snake[i].y * CELL_SIZE;

        Color snakeColor = (i == 0) ? GREEN : DARKGREEN;

        DrawRectangle(
            px + 1, py + 1,
            CELL_SIZE - 3, CELL_SIZE - 3,
            snakeColor
        );
    }

    // Booster legend.

    int legendY = startY + height * CELL_SIZE + 20;

    DrawText("FOOD", 120, legendY, 18, RED);
    DrawText("SPEED", 270, legendY, 18, SKYBLUE);
    DrawText("SHRINK", 430, legendY, 18, PURPLE);
    DrawText("EXTRA LIFE", 610, legendY, 18, GOLD);

    DrawText(
        "WASD = Move | ESC = End Game",
        320, 700, 18, RAYWHITE
    );

    if (speedTimer > 0.0f) {
        DrawText(
            "SPEED BOOST ACTIVE!",
            390, 105, 18, SKYBLUE
        );
    }
}

// ==========================================
// DRAW MENU
// ==========================================

void drawMenu(
    string widthInput,
    string heightInput,
    bool editingWidth
) {

    DrawText(
        "RETRO-SLITHER",
        330, 150, 45, SKYBLUE
    );

    DrawText(
        "Welcome to Retro-Slither!",
        345, 220, 25, RAYWHITE
    );

    DrawText(
        "Enter your map size:",
        375, 290, 22, LIGHTGRAY
    );

    DrawText(
        "Map Width:",
        330, 360, 22, RAYWHITE
    );

    DrawRectangle(
        480, 355, 100, 40,
        editingWidth ? DARKBLUE : DARKGRAY
    );

    DrawText(
        widthInput.c_str(),
        510, 362, 25, WHITE
    );

    DrawText(
        "Map Height:",
        330, 430, 22, RAYWHITE
    );

    DrawRectangle(
        480, 425, 100, 40,
        !editingWidth ? DARKBLUE : DARKGRAY
    );

    DrawText(
        heightInput.c_str(),
        510, 432, 25, WHITE
    );

    DrawText(
        "TAB = Switch field",
        350, 510, 18, LIGHTGRAY
    );

    DrawText(
        "ENTER = Start Game",
        350, 540, 18, GREEN
    );

    DrawText(
        "Minimum: 5 x 5 | Maximum: 30 x 20",
        310, 590, 18, LIGHTGRAY
    );
}

// ==========================================
// CLEANUP MEMORY
// ==========================================

void cleanupGame(
    char**& map,
    Point*& snake,
    int height
) {

    if (map != nullptr) {
        freeMap(map, height);
        map = nullptr;
    }

    if (snake != nullptr) {
        delete[] snake;
        snake = nullptr;
    }
}
