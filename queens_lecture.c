#include <stdio.h>
#include <stdlib.h>
#include "queens.h"

int K_l;
int *S_l, *R_l, *L_l;
int count_l = 0;

void queen_l(int row) {
    if (row > K_l) {
        count_l++;
        return;
    }
    for (int col = 1; col <= K_l; col++) {
        if (S_l[col] == 0 && R_l[col - row + K_l] == 0 && L_l[col + row] == 0) {
            S_l[col] = 1;
            R_l[col - row + K_l] = 1;
            L_l[col + row] = 1;
            queen_l(row + 1);
            S_l[col] = 0;
            R_l[col - row + K_l] = 0;
            L_l[col + row] = 0;
        }
    }
}

void solve_lecture(int k) {
    K_l = k;
    S_l = (int*)calloc(K_l + 1, sizeof(int));
    R_l = (int*)calloc(2 * K_l, sizeof(int));
    L_l = (int*)calloc(2 * K_l + 2, sizeof(int));
    count_l = 0;
    queen_l(1);
    printf("[Kostyuk] K=%d solutions: %d\n", K_l, count_l);
    free(S_l);
    free(R_l);
    free(L_l);
}