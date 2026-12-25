#include "queens.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>


int queensKostyk(int row, int k, int *col_used, int *diag_r, int *diag_l){
    int count = 0;
    
    if (row >= k) return 1;
    
    for (int col = 0; col < k; col++) {
        int rID = col - row + k;
        int lID = col + row;

        if (col_used[col] == 0 && diag_r[rID] == 0 && diag_l[lID] == 0){
            col_used[col] = 1;
            diag_r[rID] = 1;
            diag_l[lID] = 1;

            count += queensKostyk(row + 1, k, col_used, diag_r, diag_l);

            col_used[col] = 0;
            diag_r[rID] = 0;
            diag_l[lID] = 0;
        }
    }

    return count;
}

void solve_lecture(int k){
    int *col_used = (int *)calloc(k, sizeof(int));
    int *diag_r = (int *)calloc(2 * k, sizeof(int));
    int *diag_l = (int *)calloc(2 * k + 2, sizeof(int));

    if (col_used == NULL || diag_l == NULL || diag_r == NULL){
        printf("Error: not enough memory!\n");
        free(col_used);
        free(diag_l);
        free(diag_r);
        return;
    }
    
    printf("Kostyk solve for k = %d: %d\n", k, queensKostyk(0, k, col_used, diag_r, diag_l));

    free(col_used);
    free(diag_l);
    free(diag_r);

    return;
}