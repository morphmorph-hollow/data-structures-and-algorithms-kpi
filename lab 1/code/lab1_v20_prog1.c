#include <stdio.h>

/* Лабораторна робота 1, варіант 20, спосіб 1:
   тільки одиничні порівняння, без логічних операцій. */
int main(void)
{
    double x;
    double y = 0.0;
    int defined = 1;

    printf("Введіть x: ");
    scanf("%lf", &x);

    if (x < -19) {
        y = 2 * x * x * x + 8 * x * x;
    } else if (x <= -3) {
        defined = 0;
    } else if (x <= 0) {
        y = 2 * x * x * x + 8 * x * x;
    } else if (x < 8) {
        defined = 0;
    } else if (x < 23) {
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
