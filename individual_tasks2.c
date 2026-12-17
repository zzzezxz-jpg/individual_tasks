#include <stdio.h>
#include <windows.h>

void shift_right(int *a, int n, int k)
{
    int tmp[100];
    k %= n;
    if (k == 0) return;
    for (int i = 0; i < n; i++)
        *(tmp + (i + k) % n) = *(a + i);
    for (int *p = a, *q = tmp; p < a + n; p++, q++)   /* арифметика вказівників */
        *p = *q;
}

void print_array(const int *a, int n)
{
    for (const int *p = a; p < a + n; p++)
        printf("%d ", *p);
    printf("\n");
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int n, a[100];
    long k;

    printf("Введіть n (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100) {
        printf("Помилка: некоректний розмір\n");
        return 1;
    }
    printf("Введіть %d цілих чисел: ", n);
    for (int i = 0; i < n; i++)
        if (scanf("%d", a + i) != 1) {
            printf("Помилка: некоректний елемент\n");
            return 1;
        }
    printf("Введіть k (k >= 0): ");
    if (scanf("%ld", &k) != 1 || k < 0) {
        printf("Помилка: k має бути невід'ємним цілим\n");
        return 1;
    }

    printf("Початковий масив: ");
    print_array(a, n);
    shift_right(a, n, (int)(k % n));
    printf("Результат:        ");
    print_array(a, n);
    return 0;
}