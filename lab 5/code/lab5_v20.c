#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8 /* розмір квадратної матриці (7..10) */

/* Елемент побічної діагоналі з номером k (k = 0..N-1).
   Діагональ починається з нижнього лівого кута: A[N-1][0], A[N-2][1], ..., A[0][N-1]. */
#define DIAG(a, k) ((a)[N - 1 - (k)][(k)])

static long cmp_count; /* лічильник порівнянь */
static long swap_count; /* лічильник обмінів */

/* Сортування методу вибору побічної діагоналі за незбільшенням, на місці. */
void selection_sort_antidiagonal(int a[N][N])
{
    int k, j, max_k, tmp;

    cmp_count = 0;
    swap_count = 0;
    for (k = 0; k < N - 1; k++) {
        max_k = k;
        for (j = k + 1; j < N; j++) {
            cmp_count++;
            if (DIAG(a, j) > DIAG(a, max_k)) {
                max_k = j;
            }
        }
        if (max_k != k) {
            tmp = DIAG(a, k);
            DIAG(a, k) = DIAG(a, max_k);
            DIAG(a, max_k) = tmp;
            swap_count++;
        }
    }
}

void print_matrix(int a[N][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (i + j == N - 1) {
                printf("[%2d] ", a[i][j]); /* елемент побічної діагоналі */
            } else {
                printf(" %2d  ", a[i][j]);
            }
        }
        printf("\n");
    }
}

/* mode: 1 - діагональ уже відсортована, 2 - випадкова, 3 - обернено відсортована */
void fill_matrix(int a[N][N], int mode)
{
    int i, j, k;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            a[i][j] = 10 + rand() % 90;
        }
    }
    if (mode == 1) {
        for (k = 0; k < N; k++) {
            DIAG(a, k) = 90 - 10 * k;
        }
    } else if (mode == 3) {
        for (k = 0; k < N; k++) {
            DIAG(a, k) = 20 + 10 * k;
        }
    }
}

int main(void)
{
    int a[N][N];
    int mode;
    const char *names[] = {"", "Діагональ уже відсортована", "Випадкові числа",
                           "Діагональ відсортована у зворотному порядку"};

    srand((unsigned)time(NULL));
    for (mode = 1; mode <= 3; mode++) {
        fill_matrix(a, mode);
        printf("=== Випадок %d: %s ===\n", mode, names[mode]);
        printf("До сортування:\n");
        print_matrix(a);
        selection_sort_antidiagonal(a);
        printf("Після сортування:\n");
        print_matrix(a);
        printf("Порівнянь: %ld, обмінів: %ld\n\n", cmp_count, swap_count);
    }
    return 0;
}
