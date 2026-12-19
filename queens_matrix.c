#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "queens.h"

int K_m;
int **board_m;
int count_m = 0;

bool safe_m(int row, int col) {
    for (int i = 0; i < row; i++)
        if (board_m[i][col]) return false;
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
        if (board_m[i][j]) return false;
    for (int i = row, j = col; i >= 0 && j < K_m; i--, j++)
        if (board_m[i][j]) return false;
    return true;
}

void place_m(int row) {
    if (row == K_m) {
        count_m++;
        return;
    }
    for (int col = 0; col < K_m; col++) {
        if (safe_m(row, col)) {
            board_m[row][col] = 1;
            place_m(row + 1);
            board_m[row][col] = 0;
        }
    }
}

void solve_matrix(int k) {
    K_m = k;
    count_m = 0;
    board_m = (int**)malloc(K_m * sizeof(int*));
    for (int i = 0; i < K_m; i++)
        board_m[i] = (int*)calloc(K_m, sizeof(int));
    place_m(0);
    printf("[Matrix]  K=%d solutions: %d\n", K_m, count_m);
    for (int i = 0; i < K_m; i++) free(board_m[i]);
    free(board_m);
}