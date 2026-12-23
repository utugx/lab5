#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "queens.h"

// Можно ли поставить ферзя в клетку (row, col)?
// Смотрим вверх по столбцу и по двум диагоналям — нет ли там уже ферзя.
bool can_place(int row, int col, int **board, int size) {
    // Столбец выше
    for (int i = 0; i < row; i++) {
        if (board[i][col]) return false;
    }
    // Диагональ вверх-влево
    for (int i = row, j = col; i >= 0 && j >= 0; i--, j--) {
        if (board[i][j]) return false;
    }
    // Диагональ вверх-вправо
    for (int i = row, j = col; i >= 0 && j < size; i--, j++) {
        if (board[i][j]) return false;
    }
    return true;
}

// Рекурсивно ставим ферзей по строкам.
// Возвращаем, сколько всего расстановок получилось из этой ветки.
int backtrack_matrix(int row, int **board, int size) {
    // Все строки заполнили — нашли одну расстановку
    if (row == size) {
        return 1;
    }

    int count = 0;  // сколько нашли из текущей строки

    for (int col = 0; col < size; col++) {
        if (can_place(row, col, board, size)) {
            board[row][col] = 1;                        // ставим ферзя
            count += backtrack_matrix(row + 1, board, size);  // идём ниже
            board[row][col] = 0;                        // откат
        }
    }
    return count;
}

void solve_matrix(int k) {
    // Доска KxK, изначально пустая
    int **board = (int **)malloc(k * sizeof(int *));
    if (board == NULL) {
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

    // Начинаем с нулевой строки, счёт возвращается из рекурсии
    int matrix_count = backtrack_matrix(0, board, k);

    printf("[Matrix]  K=%d solutions: %d\n", k, matrix_count);

    // Не забываем освободить память
    for (int i = 0; i < k; i++) {
        free(board[i]);
    }
    free(board);
}