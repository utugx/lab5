#include "queens.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

bool PsblToPlace(int row, int col, int **board, int k){
    for (int i = 0; i < row; i++){
        if(board[i][col]) return false;
    }
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--){
        if (board[i][j]) return false;
    }
    for (int i = row, j = col; i >= 0 && j < k; i--, j++){
        if (board[i][j]) return false;
    }
    return true;
}

int backtrackMatrix(int row, int k, int **board){
    int count = 0;
    if (row == k){
        return 1;
    }
    for (int col = 0; col < k; col++){
        if (PsblToPlace(row, col, board, k)){
            board[row][col] = 1;
            count += backtrackMatrix(row + 1, k, board);
            board[row][col] = 0;
        }
    }
    return count;
}

void solve_matrix(int k){
    int **board = (int **)malloc(k * sizeof(int *));

    if (board == NULL){
        printf("Error: not enough memory\n");
        return;
    }

    for (int i = 0; i < k; i++) {
        board[i] = (int *)calloc(k, sizeof(int));
        if (board[i] == NULL) {
            printf("Error: not enough memory\n");
            for (int j = 0; j < i; j++) {
                free(board[j]);
            }
            free(board);
            return;
        }
    }

    printf("Matrix solve for k = %d: %d\n", k, backtrackMatrix(0, k, board));

    for (int i = 0; i < k; i++) {
        free(board[i]);
    }
    free(board);
    return;
}