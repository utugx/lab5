# Lab 5 — задача о K ферзях

Расстановка K ферзей на доске KxK так, чтобы они не били друг друга.
Два способа: матрица и алгоритм Костюка.

## Файлы

- main.c — ввод K, вызов двух функций
- queens.h — заголовок
- queens_matrix.c — матрица KxK
- queens_lecture.c — алгоритм Костюка
- queens.pro — файл для Qt Creator
- README.md — этот файл

## Как работает

### Матрица (queens_matrix.c)
Доска board[K][K]. Ставим ферзей по строкам сверху вниз.
PsblToPlace проверяет столбец и две диагонали вверх.
Если можно — ставим, идём в следующую строку, потом откат.
Проверка O(K), поэтому медленнее.

### Костюк (queens_lecture.c)
Три массива флагов: col_used, diag_r, diag_l.
diag_r = col - row + k (сдвиг чтобы не было отрицательных индексов)
diag_l = col + row
Проверка O(1), поэтому быстрее.

## Сборка

В Qt Creator: открыть queens.pro, выбрать Kit, Ctrl+B, Ctrl+R.

Через gcc:
gcc main.c queens_matrix.c queens_lecture.c -o queens
./queens

## Ввод и ошибки

Вводится одно число K, размер доски. Допустимо 1..16.

Если ввод не число (например "abc" или пусто):
Error: input error!
return 0

Если K < 1 или K > 16 (например 0, -5, 17, 100):
Error: invalid value of k, k must be in [1, 16]!
return 0

Если не хватило памяти:
Error: not enough memory
return (функция просто выходит)

## Тесты

1 -> Matrix solve for k = 1: 1 / Kostyk solve for k = 1: 1
2 -> Matrix solve for k = 2: 0 / Kostyk solve for k = 2: 0
3 -> Matrix solve for k = 3: 0 / Kostyk solve for k = 3: 0
4 -> Matrix solve for k = 4: 2 / Kostyk solve for k = 4: 2
5 -> Matrix solve for k = 5: 10 / Kostyk solve for k = 5: 10
6 -> Matrix solve for k = 6: 4 / Kostyk solve for k = 6: 4
7 -> Matrix solve for k = 7: 40 / Kostyk solve for k = 7: 40
8 -> Matrix solve for k = 8: 92 / Kostyk solve for k = 8: 92
9 -> Matrix solve for k = 9: 352 / Kostyk solve for k = 9: 352
10 -> Matrix solve for k = 10: 724 / Kostyk solve for k = 10: 724
11 -> Matrix solve for k = 11: 2680 / Kostyk solve for k = 11: 2680
12 -> Matrix solve for k = 12: 14200 / Kostyk solve for k = 12: 14200
13 -> Matrix solve for k = 13: 73712 / Kostyk solve for k = 13: 73712
14 -> Matrix solve for k = 14: 365596 / Kostyk solve for k = 14: 365596
15 -> Matrix solve for k = 15: 2279184 / Kostyk solve for k = 15: 2279184
16 -> Matrix solve for k = 16: 14772512 / Kostyk solve for k = 16: 14772512

-1 -> Error: invalid value of k, k must be in [1, 16]!
0 -> Error: invalid value of k, k must be in [1, 16]!
17 -> Error: invalid value of k, k must be in [1, 16]!
100 -> Error: invalid value of k, k must be in [1, 16]!
2147483647 -> Error: invalid value of k, k must be in [1, 16]!
-2147483648 -> Error: invalid value of k, k must be in [1, 16]!
abc -> Error: input error!
(пусто) -> Error: input error!
1.1 -> Matrix solve for k = 1: 1 / Kostyk solve for k = 1: 1
5 6 -> Matrix solve for k = 5: 10 / Kostyk solve for k = 5: 10
+8 -> Matrix solve for k = 8: 92 / Kostyk solve for k = 8: 92
"   8" -> Matrix solve for k = 8: 92 / Kostyk solve for k = 8: 92
99999999999999999999 -> Error: invalid value of k, k must be in [1, 16]!


## Сложность

Оба перебор с возвратом, экспоненциальные.
Матрица: O(K) на проверку клетки.
Костюк: O(1) на проверку клетки, поэтому быстрее.

## Git

Ветка main. Бинарники и output/ в гит не попадают, они в .gitignore.