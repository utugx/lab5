#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "queens.h"

static int boardSize;
static int **board;
static int solutionCount = 0;

// Можно ли поставить ферзя в клетку (row, col).
// Смотрим только вверх — в строках ниже ферзи ещё не расставлены.
static bool isSafe(int row, int col) {
    // Столбец: нет ли ферзя выше в этом же столбце
    for (int i = 0; i < row; i++)
        if (board[i][col]) return false;

    // Диагональ вверх-влево
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board[i][j]) return false;

    // Диагональ вверх-вправо
    for (int i = row, j = col; i >= 0 && j < boardSize; i--, j++)
        if (board[i][j]) return false;

    return true;
}

// Перебираем все варианты для текущей строки row
static void placeQueen(int row) {
    if (row == boardSize) {
        solutionCount++;
        return;
    }
    for (int col = 0; col < boardSize; col++) {
        if (isSafe(row, col)) {
            board[row][col] = 1;
            placeQueen(row + 1);
            board[row][col] = 0;   // откат
        }
    }
}

void solve_matrix(int k) {
    boardSize = k;
    solutionCount = 0;

    board = (int**)malloc(boardSize * sizeof(int*));
    for (int i = 0; i < boardSize; i++)
        board[i] = (int*)calloc(boardSize, sizeof(int));

    placeQueen(0);

    printf("[Matrix]  K=%d solutions: %d\n", boardSize, solutionCount);

    for (int i = 0; i < boardSize; i++) free(board[i]);
    free(board);
}