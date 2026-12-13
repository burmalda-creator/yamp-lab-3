#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

int main(void) {
    setlocale(LC_ALL, "Russian");

    int n, m;
    printf("Введите количество строк n (от 3 до 10): ");
    if (scanf("%d", &n) != 1 || n < 3 || n > 10) {
        fprintf(stderr, "Ошибка: количество строк должно быть от 3 до 10.\n");
        return EXIT_FAILURE;
    }
    printf("Введите количество столбцов m (до 10): ");
    if (scanf("%d", &m) != 1 || m < 1 || m > 10) {
        fprintf(stderr, "Ошибка: количество столбцов должно быть от 1 до 10.\n");
        return EXIT_FAILURE;
    }

    /* Матрица хранится по строкам в одном блоке памяти. */
    float *a = malloc((size_t)n * m * sizeof *a);
    if (a == NULL) {
        fprintf(stderr, "Ошибка выделения памяти.\n");
        return EXIT_FAILURE;
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("a[%d][%d] = ", i, j);
            if (scanf("%f", &a[i * m + j]) != 1) {
                fprintf(stderr, "Ошибка: нужно ввести число.\n");
                free(a);
                return EXIT_FAILURE;
            }
        }
    }

    float min = 0.0f;
    int min_i = -1, min_j = -1;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            float value = a[i * m + j];
            if (value > 0 && (min_i == -1 || value < min)) {
                min = value;
                min_i = i;
                min_j = j;
            }
        }
    }

    if (min_i == -1) {
        printf("В матрице нет положительных элементов.\n");
    } else {
        printf("Минимальный положительный элемент: a[%d][%d] = %g\n", min_i, min_j, min);
    }

    free(a);
    return EXIT_SUCCESS;
}
