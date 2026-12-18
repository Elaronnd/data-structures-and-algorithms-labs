#include <stdio.h>

#define N 7

static void print_matrix(int a[N][N]) {
    printf("\nМатриця A[%d][%d]:\n", N, N);
    printf("          ");
    for (int j = 0; j < N; j++) {
        printf("стовп %-4d", j + 1);
    }
    printf("\n");

    for (int i = 0; i < N; i++) {
        printf("рядок %-3d ", i + 1);
        for (int j = 0; j < N; j++) {
            printf("%7d ", a[i][j]);
        }
        printf("\n");
    }
}

static void print_secondary_diagonal(int a[N][N]) {
    printf("Побічна діагональ (від нижнього лівого до верхнього правого кута):");
    for (int k = 0; k < N; k++) {
        printf(" %d", a[N - 1 - k][k]);
    }
    printf("\n");
}

static int is_non_increasing(int a[N][N]) {
    for (int k = 0; k < N - 1; k++) {
        if (a[N - 1 - k][k] < a[N - 2 - k][k + 1]) {
            return 0;
        }
    }
    return 1;
}

static void bubble_sort_secondary_diagonal(int a[N][N], long *comparisons,
                                           long *swaps, int *passes) {
    *comparisons = 0;
    *swaps = 0;
    *passes = 0;

    for (int pass = 0; pass < N - 1; pass++) {
        int swapped = 0;
        (*passes)++;

        for (int k = 0; k < N - 1 - pass; k++) {
            int row1 = N - 1 - k;
            int col1 = k;
            int row2 = N - 2 - k;
            int col2 = k + 1;

            (*comparisons)++;
            if (a[row1][col1] < a[row2][col2]) {
                int temp = a[row1][col1];
                a[row1][col1] = a[row2][col2];
                a[row2][col2] = temp;
                (*swaps)++;
                swapped = 1;
            }
        }

        if (!swapped) {
            break;
        }
    }
}

int main(void) {
    int a[N][N];
    long comparisons = 0;
    long swaps = 0;
    int passes = 0;

    printf("Бульбашкове сортування з прапорцем (Алгоритм №2).\n");
    printf("Сортування побічної діагоналі за незбільшенням на тому самому місці.\n");
    printf("Введіть матрицю цілих чисел розміру %d×%d:\n", N, N);

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Помилка: некоректне введення матриці.\n");
                return 1;
            }
        }
    }

    print_matrix(a);
    print_secondary_diagonal(a);

    bubble_sort_secondary_diagonal(a, &comparisons, &swaps, &passes);

    print_matrix(a);
    print_secondary_diagonal(a);

    printf("\nПеревірка: побічна діагональ відсортована за незбільшенням: %s\n", is_non_increasing(a) ? "ТАК" : "НІ");
    printf("Проходів: %d\n", passes);
    printf("Порівнянь: %ld\n", comparisons);
    printf("Обмінів: %ld\n", swaps);

    return 0;
}
