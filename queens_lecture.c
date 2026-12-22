#include <stdio.h>
#include <stdlib.h>
#include "queens.h"

int lecture_size;
int *col_used;
int *diag_right;
int *diag_left;
int lecture_count = 0;

void backtrack_lecture(int row) {
    if (row > lecture_size) {
        lecture_count++;
        return;
    }

    for (int col = 1; col <= lecture_size; col++) {
        int r_idx = col - row + lecture_size; // правая диагональ
        int l_idx = col + row;                // левая диагональ

        if (col_used[col] == 0 &&
            diag_right[r_idx] == 0 &&
            diag_left[l_idx] == 0) {

            // отмечаем занятое
            col_used[col] = 1;
            diag_right[r_idx] = 1;
            diag_left[l_idx] = 1;

            backtrack_lecture(row + 1);

            // снимаем отметки
            col_used[col] = 0;
            diag_right[r_idx] = 0;
            diag_left[l_idx] = 0;
        }
    }
}

void solve_lecture(int k) {
    lecture_size = k;
    lecture_count = 0;

    col_used = (int *)calloc(lecture_size + 1, sizeof(int));
    diag_right = (int *)calloc(2 * lecture_size, sizeof(int));
    diag_left = (int *)calloc(2 * lecture_size + 2, sizeof(int));

    backtrack_lecture(1);

    printf("[Kostyuk] K=%d solutions: %d\n", lecture_size, lecture_count);

    free(col_used);
    free(diag_right);
    free(diag_left);
}