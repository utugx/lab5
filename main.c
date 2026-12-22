#include <stdio.h>
#include "queens.h"

int main() {
    int k;
    printf("INPUT K: ");
    if (scanf("%d", &k) != 1) {
        printf("Error: expected an integer\n");
        return 0;
    }
    if (k < 1) {
        printf("Error: K must be positive\n");
        return 0;
    }
    if (k > 20) {
        printf("Error: K too large (max 20)\n");
        return 0;
    }

    printf("\n=== K = %d ===\n", k);
    solve_matrix(k);
    solve_lecture(k);

    return 0;
}

// Тесты (OEIS A000170). Оба способа должны дать одно и то же:
// K=1 -> 1, K=2 -> 0, K=3 -> 0, K=4 -> 2, K=5 -> 10,
// K=6 -> 4, K=7 -> 40, K=8 -> 92, K=9 -> 352, K=10 -> 724,
// K=11 -> 2680, K=12 -> 14200, K=13 -> 73712, K=14 -> 365596,
// K=15 -> 2279184, K=16 -> 14772512
// Плохие вводы (код возврата 1):
// 0, -5 -> "Error: K must be positive"
// 21    -> "Error: K too large (max 20)"
// abc   -> "Error: expected an integer"