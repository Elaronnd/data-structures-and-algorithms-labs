#include <stdio.h>

#define ROWS 7
#define COLS 8

static void print_matrix(float a[ROWS][COLS]) {
    printf("\nМатриця A[%d][%d]:\n", ROWS, COLS);

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%7.2f ", a[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

static int binary_search_alg2(const float row[], int n, float x, long *steps) {
    int left = 0;
    int right = n - 1;

    while (left < right) {
        int mid = left + (right - left) / 2;

        (*steps)++;
        if (row[mid] < x) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }

    (*steps)++;
    if (row[left] == x) {
        return left;
    }

    return -1;
}

static int linear_search(float a[ROWS][COLS], float x, int *row, int *col, long *steps) {
    *steps = 0;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            (*steps)++;
            if (a[i][j] == x) {
                *row = i;
                *col = j;
                return 1;
            }
        }
    }

    return 0;
}

static void search_and_print(float a[ROWS][COLS], float x) {
    int found_row = -1;
    int found_col = -1;
    long binary_steps = 0;

    for (int i = 0; i < ROWS; i++) {
        long row_steps = 0;
        int j = binary_search_alg2(a[i], COLS, x, &row_steps);
        binary_steps += row_steps;

        if (j != -1) {
            found_row = i;
            found_col = j;
            break;
        }
    }

    printf("x = %.2f: ", x);
    if (found_row != -1) {
        printf("Знайдено [%d][%d]", found_row + 1, found_col + 1);
    } else {
        printf("Не знайдено");
    }
    printf(", Кроків: %ld (двійковий); ", binary_steps);

    int linear_row = -1;
    int linear_col = -1;
    long linear_steps = 0;
    int linear_found = linear_search(a, x, &linear_row, &linear_col, &linear_steps);

    if (linear_found) {
        printf("Знайдено [%d][%d], кроків: %ld (лінійний)\n",
               linear_row + 1, linear_col + 1, linear_steps);
    } else {
        printf("Не знайдено, кроків: %ld (лінійний)\n", linear_steps);
    }
}

int main(void) {
    float a[ROWS][COLS];
    float x;

    printf("Двійковий пошук, алгоритм №2.\n");
    printf("Введіть дійсне число x для пошуку:\n");

    if (scanf("%f", &x) != 1) {
        printf("Помилка: некоректне значення x.\n");
        return 1;
    }

    for (int i = 0; i < ROWS; i++) {
        printf("Рядок %d:\n", i + 1);
        for (int j = 0; j < COLS; j++) {
            if (scanf("%f", &a[i][j]) != 1) {
                printf("Некоректний елемент матриці.\n");
                return 1;
            }
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 1; j < COLS; j++) {
            if (a[i][j] < a[i][j - 1]) {
                printf("Рядок %d не впорядкований за незменшенням.\n", i + 1);
                return 1;
            }
        }
    }

    print_matrix(a);
    search_and_print(a, x);

    while (1) {
        printf("\nВведіть наступне значення x:\n");
        if (scanf("%f", &x) != 1) {
            break;
        }
        search_and_print(a, x);
    }

    printf("\nЗавершення роботи.\n");
    return 0;
}
