#include <stdio.h>
#include <math.h>
#include <windows.h>

int compute(double x, double y, double *z)
{
    if (fabs(x) > 1.0) return 0;
    if (fabs(cos(y)) < 1e-12) return 0;
    *z = sqrt(1.0 - x * x) + tan(y);
    return isfinite(*z);
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    double x, y, z;
    printf("Введіть x та y (y в радіанах): ");
    if (scanf("%lf %lf", &x, &y) != 2) {
        printf("Помилка: некоректне введення\n");
        return 1;
    }
    if (compute(x, y, &z))
        printf("z = %.6f\n", z);
    else
        printf("Недопустимі аргументи (потрібно |x| <= 1, cos(y) != 0)\n");
    return 0;
}