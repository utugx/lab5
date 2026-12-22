#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "queens.h"

int matrix_size;
int **board;
int matrix_count = 0;

// можно ли поставить ферзя в (row, col)
bool can_place(int row, int col) {
    // столбец выше
    for (int i = 0; i < row; i++) {
        if (board[i][col]) return false;
    }
    // диагональ вверх-влево
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j]) return false;
    }
    // диагональ вверх-вправо
    for (int i = row, j = col; i >= 0 && j < matrix_size; i--, j++) {
        if (board[i][j]) return false;
    }
    return true;
}

void backtrack_matrix(int row) {
    if (row == matrix_size) {
        matrix_count++;
        return;
    }

    for (int col = 0; col < matrix_size; col++) {
        if (can_place(row, col)) {
            board[row][col] = 1;         // ставим ферзя
            backtrack_matrix(row + 1);   // идём ниже
            board[row][col] = 0;         // откат
        }
    }
}

void solve_matrix(int k) {
    matrix_size = k;
    matrix_count = 0;

    board = (int **)malloc(matrix_size * sizeof(int *));
    for (int i = 0; i < matrix_size; i++) {
        board[i] = (int *)calloc(matrix_size, sizeof(int));
    }

    backtrack_matrix(0);

    printf("[Matrix]  K=%d solutions: %d\n", matrix_size, matrix_count);

    for (int i = 0; i < matrix_size; i++) {
        free(board[i]);
    }
    free(board);
}