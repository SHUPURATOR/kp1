#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#define LIMIT 100

int main(void)
{
    setlocale(LC_ALL, "RUS");
    double a[LIMIT][LIMIT];
    int rows, cols, pairs = 0, found = 0;

    printf("******************************************************************************\n");
    printf("* %-100s *\n", "");
    printf("* %-100s *\n", "Курсовой проект по дисциплине:");
    printf("* %-100s *\n", "    \"Основы программирования и алгоритмизации\"");
    printf("* %-100s *\n", "Тема: \"Реализация динамического многомерного массива\"");
    printf("* %-100s *\n", "Выполнил(а): Баранов А.Ю., группа бОТИ-262");
    printf("* %-100s *\n", "");
    printf("******************************************************************************\n");

    printf("\n");
    printf("*Программа проверит, есть ли в матрице ровно одна пара равных элементов.\n");
    printf("  Равные значения могут располагаться в любых ячейках, поэтому\n");
    printf("  просматривается весь массив.\n");
    printf("\n");
    printf("*Также программа выведет номера строк, в которых знаки соседних\n");
    printf("  элементов чередуются: плюс, минус, плюс, минус и т.д.\n");
    printf("\n");

    printf("Введите число строк и столбцов (1–100): ");
    scanf("%d %d", &rows, &cols);

    puts("Введите элементы по строкам. Дробная часть через точку.");
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%lf", &a[i][j]);

    int count = rows * cols;
    for (int p = 0; p < count - 1 && pairs < 2; p++) {
        for (int q = p + 1; q < count; q++) {
            if (a[p / cols][p % cols] == a[q / cols][q % cols]) {
                pairs++;
                if (pairs == 2) break;
            }
        }
    }
    printf("Ровно одна пара равных элементов: %s.\n", pairs == 1 ? "да" : "нет");

    printf("Строки с чередованием знаков:");
    for (int i = 0; i < rows; i++) {
        int alt = a[i][0] != 0;
        for (int j = 1; j < cols && alt; j++) {
            alt = a[i][j] != 0 &&
                (a[i][j - 1] > 0) != (a[i][j] > 0);
        }
        if (alt) {
            printf(" %d", i + 1);
            found = 1;
        }
    }
    puts(found ? "." : " нет.");
    return 0;
}
