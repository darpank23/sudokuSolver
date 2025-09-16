#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

void printGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (i % 3 == 0 && i != 0) {
            printf("------+-------+------\n");
        }
        for (int j = 0; j < SIZE; j++) {
            if (j % 3 == 0 && j != 0) {
                printf("| ");
            }
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

bool isValid(int grid[SIZE][SIZE], int row, int col, int num) {
    for (int i = 0; i < SIZE; i++) {
        if (grid[row][i] == num) {
            return false;
        }
    }
    
    for (int i = 0; i < SIZE; i++) {
        if (grid[i][col] == num) {
            return false;
        }
    }
    
    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;
    for (int i = boxRow; i < boxRow + 3; i++) {
        for (int j = boxCol; j < boxCol + 3; j++) {
            if (grid[i][j] == num) {
                return false;
            }
        }
    }
    
    return true;
}

// Function to find empty cell (returns true if found)
bool findEmpty(int grid[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (grid[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

// Recursive backtracking function to solve Sudoku
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;
    
    if (!findEmpty(grid, &row, &col)) {
        return true;
    }
    
    // Try numbers 1-9
    for (int num = 1; num <= 9; num++) {
        if (isValid(grid, row, col, num)) {
            grid[row][col] = num;
            
            if (solveSudoku(grid)) {
                return true;
            }
            
            grid[row][col] = 0;
        }
    }
    
    return false;
}

// Function to validate initial Sudoku grid
bool isValidInitialGrid(int grid[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] != 0) {
                int temp = grid[i][j];
                grid[i][j] = 0;
                
                if (!isValid(grid, i, j, temp)) {
                    grid[i][j] = temp;
                    return false;
                }
                
                grid[i][j] = temp;
            }
        }
    }
    return true;
}

int main() {
    // Example Sudoku puzzle (0 represents empty cells)
    int grid[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
    
    printf("Original Sudoku puzzle:\n");
    printf("=======================\n");
    printGrid(grid);
    
    // Validate initial grid
    if (!isValidInitialGrid(grid)) {
        printf("\nInvalid initial Sudoku grid!\n");
        return 1;
    }
    
    printf("\nSolving...\n");
    
    if (solveSudoku(grid)) {
        printf("\nSolved Sudoku:\n");
        printf("==============\n");
        printGrid(grid);
    } else {
        printf("\nNo solution exists for this Sudoku puzzle.\n");
    }
    
    return 0;
}