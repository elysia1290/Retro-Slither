#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

// Function declarations
char **createMap(int width, int height);
void freeMap(char **map, int height);
void initializeMap(char **map, int width, int hepight);
void placeObstacles(char **map, int width, int height);
void placeFood(char **map, int width, int height, int *foodX, int *foodY);
void drawGame(char **map, int width, int height,
              int *snakeX, int *snakeY, int length,
              int foodX, int foodY, int score);
int isSnakePosition(int *snakeX, int *snakeY,
                    int length, int x, int y);
int playGame(int width, int height);

int main() {
    int width, height;
    int playAgain = 1;

    srand((unsigned int)time(NULL));

    printf("================================\n");
    printf("       RETRO-SLITHER\n");
    printf("================================\n");

    while (1) {
        printf("Enter map width (minimum 5): ");

        if (scanf("%d", &width) != 1 || width < 5) {
            printf("Invalid width!\n");
            return 1;
        }

        printf("Enter map height (minimum 5): ");

        if (scanf("%d", &height) != 1 || height < 5) {
            printf("Invalid height!\n");
            return 1;
        }

        break;
    }

    while (playAgain) {
        playAgain = playGame(width, height);

        if (playAgain) {
            printf("\nStarting a new game...\n");
            Sleep(1000);
        }
    }

    printf("\nThanks for playing Retro-Slither!\n");

    return 0;
}

// Create a 2D map using dynamic memory
char **createMap(int width, int height) {
    char **map = malloc(height * sizeof(char *));

    if (map == NULL) {
        return NULL;
    }

    for (int i = 0; i < height; i++) {
        map[i] = malloc(width * sizeof(char));

        if (map[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(map[j]);
            }

            free(map);
            return NULL;
        }
    }

    return map;
}

// Free all memory used by the map
void freeMap(char **map, int height) {
    for (int i = 0; i < height; i++) {
        free(map[i]);
    }

    free(map);
}

// Fill the map with empty spaces
void initializeMap(char **map, int width, int height) {
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            map[y][x] = ' ';
        }
    }
}

// Check whether a position is occupied by the snake
int isSnakePosition(int *snakeX, int *snakeY,
                    int length, int x, int y) {
    for (int i = 0; i < length; i++) {
        if (snakeX[i] == x && snakeY[i] == y) {
            return 1;
        }
    }

    return 0;
}

// Place random obstacles on the map
void placeObstacles(char **map, int width, int height) {
    int obstacleCount = (width * height) / 12;

    for (int i = 0; i < obstacleCount; i++) {
        int x, y;

        do {
            x = rand() % width;
            y = rand() % height;
        } while (
            map[y][x] != ' ' ||
            (x >= width / 2 - 1 && x <= width / 2 + 1 &&
             y >= height / 2 - 1 && y <= height / 2 + 1)
        );

        map[y][x] = '#';
    }
}

// Place food in a random empty position
void placeFood(char **map, int width, int height,
               int *foodX, int *foodY) {
    do {
        *foodX = rand() % width;
        *foodY = rand() % height;
    } while (map[*foodY][*foodX] != ' ');
}

// Display the map and the snake
void drawGame(char **map, int width, int height,
              int *snakeX, int *snakeY, int length,
              int foodX, int foodY, int score) {
    system("cls");

    printf("========== RETRO-SLITHER ==========\n");
    printf("Score: %d\n", score);
    printf("Controls: W A S D | Q = Quit\n\n");

    // Draw the top border
    for (int x = 0; x < width + 2; x++) {
        printf("# ");
    }
    printf("\n");

    for (int y = 0; y < height; y++) {
        printf("# ");

        for (int x = 0; x < width; x++) {
            if (x == snakeX[0] && y == snakeY[0]) {
                printf("O ");
            }
            else if (isSnakePosition(snakeX, snakeY, length, x, y)) {
                printf("o ");
            }
            else if (x == foodX && y == foodY) {
                printf("* ");
            }
            else {
                printf("%c ", map[y][x] == '#' ? '#' : '.');
            }
        }

        printf("#\n");
    }

    // Draw the bottom border
    for (int x = 0; x < width + 2; x++) {
        printf("# ");
    }
    printf("\n");
}

// Main game loop
int playGame(int width, int height) {
    char **map = createMap(width, height);

    if (map == NULL) {
        printf("Could not create map!\n");
        return 0;
    }

    int capacity = width * height;

    int *snakeX = malloc(capacity * sizeof(int));
    int *snakeY = malloc(capacity * sizeof(int));

    if (snakeX == NULL || snakeY == NULL) {
        printf("Could not allocate snake memory!\n");

        free(snakeX);
        free(snakeY);
        freeMap(map, height);

        return 0;
    }

    initializeMap(map, width, height);
    placeObstacles(map, width, height);

    // Set the initial snake position
    int length = 3;

    int startX = width / 2;
    int startY = height / 2;

    for (int i = 0; i < length; i++) {
        snakeX[i] = startX - i;
        snakeY[i] = startY;
    }

    int foodX, foodY;
    placeFood(map, width, height, &foodX, &foodY);

    // Direction: 0 = right, 1 = left, 2 = up, 3 = down
    int direction = 0;

    int score = 0;
    int running = 1;

    while (running) {
        drawGame(map, width, height,
                 snakeX, snakeY, length,
                 foodX, foodY, score);

        // Read keyboard input without waiting for Enter
        if (_kbhit()) {
            char key = _getch();

            if (key == 'q' || key == 'Q') {
                running = 0;
                break;
            }

            if ((key == 'w' || key == 'W') && direction != 3) {
                direction = 2;
            }
            else if ((key == 's' || key == 'S') && direction != 2) {
                direction = 3;
            }
            else if ((key == 'a' || key == 'A') && direction != 0) {
                direction = 1;
            }
            else if ((key == 'd' || key == 'D') && direction != 1) {
                direction = 0;
            }
        }

        // Calculate the next head position
        int newX = snakeX[0];
        int newY = snakeY[0];

        if (direction == 0) newX++;
        if (direction == 1) newX--;
        if (direction == 2) newY--;
        if (direction == 3) newY++;

        int ateFood = (newX == foodX && newY == foodY);

        // Check collision with map boundaries
        if (newX < 0 || newX >= width ||
            newY < 0 || newY >= height) {
            running = 0;
            break;
        }

        // Check collision with obstacles
        if (map[newY][newX] == '#') {
            running = 0;
            break;
        }

        // Check collision with the snake's body
        int bodyLimit = length;

        // The tail moves away if the snake does not eat food
        if (!ateFood) {
            bodyLimit--;
        }

        if (isSnakePosition(snakeX, snakeY,
                            bodyLimit, newX, newY)) {
            running = 0;
            break;
        }

        // Increase snake length when eating food
        if (ateFood) {
            length++;
            score += 10;
        }

        // Move the snake's body
        for (int i = length - 1; i > 0; i--) {
            snakeX[i] = snakeX[i - 1];
            snakeY[i] = snakeY[i - 1];
        }

        // Update the head position
        snakeX[0] = newX;
        snakeY[0] = newY;

        // Generate new food
        if (ateFood) {
            placeFood(map, width, height, &foodX, &foodY);
        }
      
        Sleep(180);
    }

    drawGame(map, width, height,
             snakeX, snakeY, length,
             foodX, foodY, score);

    printf("\nGAME OVER!\n");
    printf("Final score: %d\n", score);

    // Ask whether the player wants to play again
    printf("\nPlay again? (1 = Yes, 0 = No): ");

    int again;
    if (scanf("%d", &again) != 1) {
        again = 0;
    }

    // Release allocated memory
    free(snakeX);
    free(snakeY);
    freeMap(map, height);

    return again == 1;
}
