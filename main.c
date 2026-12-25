#include <stdio.h>
#include "queens.h"

int main() {
    int k;
    printf("INPUT K: ");
    if (scanf("%d", &k) != 1){
        printf("Error: input error!\n");
        return 0;
    }

    if (k < 1 || k > 16){
        printf("Error: invalid value of k, k must be in [1, 16]!\n");
        return 0;
    }

    solve_matrix(k);
    solve_lecture(k);

    return 0;
}