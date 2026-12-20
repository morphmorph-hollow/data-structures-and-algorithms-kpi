#include <stdio.h>

/* Лабораторна робота 1, варіант 20, спосіб 2:
   з використанням булевих (логічних) операцій. */
int main(void)
{
    double x;
    double y = 0.0;
    int defined = 1;

    printf("Введіть x: ");
    scanf("%lf", &x);

    if (x < -19 || (x > -3 && x <= 0)) {
        y = 2 * x * x * x + 8 * x * x;
    } else if (x >= 8 && x < 23) {
        y = -5 * x * x * x + 10;
    } else {
        defined = 0;
    }

    if (defined) {
        printf("y(%g) = %.4f\n", x, y);
    } else {
        printf("Функція для x = %g не існує\n", x);
    }
    return 0;
}
