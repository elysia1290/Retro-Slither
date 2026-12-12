#include <stdio.h>
#include <stdlib.h>

int main() {
    int width, height;

    // Ask the player to enter the map width
    printf("Enter map width (minimum 5): ");
    if (scanf("%d", &width) != 1 || width < 5) {
        printf("Invalid width! Please enter a number of at least 5.\n");
        return 1;
    }

    // Ask the player to enter the map height
    printf("Enter map height (minimum 5): ");
    if (scanf("%d", &height) != 1 || height < 5) {
        printf("Invalid height! Please enter a number of at least 5.\n");
        return 1;
    }

    // Allocate memory for the map
    int **map = malloc(height * sizeof(int *));

    if (map == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Allocate memory for each row
    int allocatedRows = 0;

    for (int i = 0; i < height; i++) {
        map[i] = malloc(width * sizeof(int));

        if (map[i] == NULL) {
            printf("Memory allocation failed!\n");

            for (int j = 0; j < allocatedRows; j++) {
                free(map[j]);
            }

            free(map);
            return 1;
        }

        allocatedRows++;
    }

    // Initialize every cell to 0
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            map[i][j] = 0;
        }
    }

    // Display the map
    printf("\nYour map:\n");

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf(". ");
        }
        printf("\n");
    }

    // Free allocated memory
    for (int i = 0; i < height; i++) {
        free(map[i]);
    }

    free(map);

    printf("\nMap created successfully!\n");

    return 0;
}
