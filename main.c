#include <stdio.h>
#include "queens.h"

int main() {
    int k;
    printf("INPUT K: ");
    scanf("%d", &k);
    if (k < 1) return 1;
    printf("\n=== K = %d ===\n", k);
    solve_matrix(k);
    solve_lecture(k);
    return 0;
}