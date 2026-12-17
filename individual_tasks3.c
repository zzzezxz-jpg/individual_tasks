#include <stdio.h>
#include <string.h>
#include <windows.h>

void squeeze_spaces(char *s)
{
    char *r = s, *w = s;
    int prev_space = 0;
    while (*r) {
        if (*r == ' ') {
            if (!prev_space) { *w++ = ' '; prev_space = 1; }
        } else {
            *w++ = *r;
            prev_space = 0;
        }
        r++;
    }
    *w = '\0';
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    char buf[256];
    printf("Введіть рядок: ");
    if (fgets(buf, sizeof buf, stdin) == NULL) {
        printf("Помилка читання\n");
        return 1;
    }
    buf[strcspn(buf, "\r\n")] = '\0';

    printf("Початковий: \"%s\"\n", buf);
    squeeze_spaces(buf);
    printf("Результат:  \"%s\"\n", buf);
    return 0;
}