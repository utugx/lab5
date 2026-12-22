#include <stdio.h>
#include <stdlib.h>
#include "queens.h"

// Размер доски (сторона квадрата)
static int boardSize;

// usedColumn[c] == 1, если столбец c уже занят ферзём
static int *usedColumn;

// usedMainDiag[d] == 1, если главная диагональ (col - row) занята.
// Индекс сдвинут на +boardSize, потому что col - row может быть отрицательным.
static int *usedMainDiag;

// usedAntiDiag[d] == 1, если побочная диагональ (col + row) занята.
static int *usedAntiDiag;

static int solutionCount = 0;

// Ставим ферзя в строку row (строки нумеруются с 1)
static void placeQueen(int row) {
    if (row > boardSize) {
        solutionCount++;
        return;
    }
    for (int col = 1; col <= boardSize; col++) {
        // Индексы диагоналей считаем заранее, чтобы не повторять формулу
        int mainIdx = col - row + boardSize;
        int antiIdx = col + row;

        if (usedColumn[col] == 0 && usedMainDiag[mainIdx] == 0 && usedAntiDiag[antiIdx] == 0) {
            usedColumn[col] = 1;
            usedMainDiag[mainIdx] = 1;
            usedAntiDiag[antiIdx] = 1;

            placeQueen(row + 1);

            // Откат: снимаем ферзя, чтобы попробовать другой столбец
            usedColumn[col] = 0;
            usedMainDiag[mainIdx] = 0;
            usedAntiDiag[antiIdx] = 0;
        }
    }
}

void solve_lecture(int k) {
    boardSize = k;
    usedColumn   = (int*)calloc(boardSize + 1, sizeof(int));
    usedMainDiag = (int*)calloc(2 * boardSize, sizeof(int));
    usedAntiDiag = (int*)calloc(2 * boardSize + 2, sizeof(int));
    solutionCount = 0;

    placeQueen(1);

    printf("[Kostyuk] K=%d solutions: %d\n", boardSize, solutionCount);

    free(usedColumn);
    free(usedMainDiag);
    free(usedAntiDiag);
}