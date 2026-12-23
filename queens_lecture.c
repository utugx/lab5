#include <stdio.h>
#include <stdlib.h>
#include "queens.h"

// Рекурсивно ставим ферзей по строкам
// Возвращаем, сколько всего расстановок получилось из этой ветки
int backtrack_lecture(int row, int size, int *col_used, int *diag_right, int *diag_left) {
    // Все строки заполнили — нашли одну расстановку
    if (row > size) {
        return 1;
    }

    int count = 0;  // сколько нашли из текущей строки

    for (int col = 1; col <= size; col++) {
        // Индексы диагоналей. Сдвиг +size нужен, чтобы не уйти в минус
        int r_idx = col - row + size; // правая диагональ (col - row)
        int l_idx = col + row;        // левая диагональ  (col + row)

        // Столбец и обе диагонали свободны?
        if (col_used[col] == 0 &&
            diag_right[r_idx] == 0 &&
            diag_left[l_idx] == 0) {

            // Занимаем столбец и диагонали
            col_used[col] = 1;
            diag_right[r_idx] = 1;
            diag_left[l_idx] = 1;

            // Идём ставить ферзя в следующую строку
            count += backtrack_lecture(row + 1, size, col_used, diag_right, diag_left);

            // Откат: освобождаем, чтобы попробовать другой столбец
            col_used[col] = 0;
            diag_right[r_idx] = 0;
            diag_left[l_idx] = 0;
        }
    }
    return count;
}

void solve_lecture(int k) {
    // Массивы-флаги: занят ли столбец / диагональ
    int *col_used   = (int *)calloc(k + 1, sizeof(int));
    int *diag_right = (int *)calloc(2 * k, sizeof(int));
    int *diag_left  = (int *)calloc(2 * k + 2, sizeof(int));

    // Проверяем, что память выделилась
    if (col_used == NULL || diag_right == NULL || diag_left == NULL) {
        printf("Error: not enough memory\n");
        free(col_used);
        free(diag_right);
        free(diag_left);
        return;
    }

    // Начинаем с первой строки, счёт возвращается из рекурсии
    int lecture_count = backtrack_lecture(1, k, col_used, diag_right, diag_left);

    printf("[Kostyuk] K=%d solutions: %d\n", k, lecture_count);

    free(col_used);
    free(diag_right);
    free(diag_left);
}