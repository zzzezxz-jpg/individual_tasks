#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

typedef struct {
    char brand[81];
    char number[81];
    double mileage;
} Car;

static int read_line(const char *prompt, char *dst, size_t size)
{
    char buf[256];
    printf("%s", prompt);
    if (!fgets(buf, sizeof buf, stdin)) return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    if (buf[0] == '\0' || strlen(buf) >= size) return 0;
    strcpy(dst, buf);
    return 1;
}

static int read_double(const char *prompt, double *v)
{
    char buf[256], *end;
    printf("%s", prompt);
    if (!fgets(buf, sizeof buf, stdin)) return 0;
    *v = strtod(buf, &end);
    while (*end == ' ' || *end == '\n' || *end == '\r') end++;
    return end != buf && *end == '\0';
}

int select_cars(const Car *src, int n, Car *dst, double limit)
{
    int m = 0;
    for (int i = 0; i < n; i++)
        if (src[i].mileage < limit)
            dst[m++] = src[i];
    return m;
}

void sort_by_mileage(Car *a, int n)          /* стабільне сортування вставками */
{
    for (int i = 1; i < n; i++) {
        Car key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j].mileage > key.mileage) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Car cars[100], res[100];
    double n_in, limit;
    int n;

    if (!read_double("Кількість записів (1-100): ", &n_in) ||
        n_in != (int)n_in || n_in < 1 || n_in > 100) {
        printf("Помилка: некоректна кількість\n");
        return 1;
    }
    n = (int)n_in;

    for (int i = 0; i < n; i++) {
        printf("Запис %d\n", i + 1);
        if (!read_line("  Марка: ", cars[i].brand, sizeof cars[i].brand) ||
            !read_line("  Номер: ", cars[i].number, sizeof cars[i].number) ||
            !read_double("  Пробіг: ", &cars[i].mileage) || cars[i].mileage < 0) {
            printf("Помилка: некоректні дані\n");
            return 1;
        }
    }
    if (!read_double("Максимальний пробіг (виберемо менші): ", &limit)) {
        printf("Помилка: некоректне число\n");
        return 1;
    }

    int m = select_cars(cars, n, res, limit);
    if (m == 0) {
        printf("Відповідних записів немає\n");
        return 0;
    }
    sort_by_mileage(res, m);
    printf("\n%-20s %-15s %s\n", "Марка", "Номер", "Пробіг");
    for (int i = 0; i < m; i++)
        printf("%-20s %-15s %.2f\n", res[i].brand, res[i].number, res[i].mileage);
    return 0;
}