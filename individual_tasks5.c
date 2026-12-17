#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

typedef struct {
    char brand[81];
    char number[81];
    double mileage;
} Car;

/* розбір рядка "марка;номер;пробіг"; 1 — успіх */
static int parse_line(char *line, Car *c)
{
    line[strcspn(line, "\r\n")] = '\0';
    char *p1 = strchr(line, ';');
    if (!p1) return 0;
    char *p2 = strchr(p1 + 1, ';');
    if (!p2 || strchr(p2 + 1, ';')) return 0;

    *p1 = '\0';
    *p2 = '\0';
    if (line[0] == '\0' || p1[1] == '\0') return 0;
    if (strlen(line) > 80 || strlen(p1 + 1) > 80) return 0;

    char *end;
    double v = strtod(p2 + 1, &end);
    if (end == p2 + 1 || *end != '\0' || v < 0) return 0;

    strcpy(c->brand, line);
    strcpy(c->number, p1 + 1);
    c->mileage = v;
    return 1;
}

static void sort_by_mileage(Car *a, int n)   /* стабільне */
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
    char line[256];
    int n = 0, m = 0, lineno = 0;
    double limit;

    printf("Максимальний пробіг (виберемо менші): ");
    if (scanf("%lf", &limit) != 1) {
        printf("Помилка: некоректне число\n");
        return 1;
    }

    FILE *in = fopen("input.txt", "r");
    if (!in) {
        printf("Помилка: не вдалося відкрити input.txt\n");
        return 1;
    }
    while (fgets(line, sizeof line, in)) {
        lineno++;
        if (n >= 100) {
            printf("Досягнуто ліміт 100 записів, решту ігноровано\n");
            break;
        }
        if (parse_line(line, &cars[n]))
            n++;
        else
            printf("Рядок %d: некоректний запис, пропущено\n", lineno);
    }
    fclose(in);

    for (int i = 0; i < n; i++)
        if (cars[i].mileage < limit)
            res[m++] = cars[i];

    if (m == 0) {
        printf("Відповідних записів немає\n");
        return 0;
    }
    sort_by_mileage(res, m);

    FILE *out = fopen("output.txt", "w");
    if (!out) {
        printf("Помилка: не вдалося створити output.txt\n");
        return 1;
    }
    for (int i = 0; i < m; i++)
        fprintf(out, "%s;%s;%.2f\n", res[i].brand, res[i].number, res[i].mileage);
    fprintf(out, "%d\n", m);
    fclose(out);

    printf("Записано %d записів у output.txt\n", m);
    return 0;
}