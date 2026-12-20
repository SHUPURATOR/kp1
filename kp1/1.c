#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>

void fill_console(double** matrix, int rows, int cols)
{
    puts("Введите элементы по строкам. Дробная часть через запятую.");
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            scanf("%lf", *(matrix + i) + j);
}


void fill_random(double** matrix, int rows, int cols)
{
    double low, high;

    printf("Нижняя и верхняя границы значений: ");
    scanf("%lf %lf", &low, &high);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            *(*(matrix + i) + j) = floor((low + (double)rand() / RAND_MAX * (high - low)) * 10 + 0.5) / 10;
}

void print_matrix(double** matrix, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            printf("%9.2f", matrix[i][j]);
        printf("\n");
    }
}

int count_pairs(double** matrix, int rows, int cols)
{
    int pairs = 0;
    int total = rows * cols;

    for (int p = 0; p < total - 1 && pairs < 2; p++)
        for (int q = p + 1; q < total && pairs < 2; q++)
            if (*(*(matrix + p / cols) + p % cols) == *(*(matrix + q / cols) + q % cols))
                pairs++;
    return pairs;
}

int alt(double* row, int cols)
{
    int result = (*row != 0);

    for (int j = 1; j < cols && result; j++)
        result = (*(row + j) != 0) && ((*(row + j - 1) > 0) != (*(row + j) > 0));
    return result;
}

void show_results(double** matrix, int rows, int cols)
{
    int pairs = count_pairs(matrix, rows, cols);
    int found = 0;

    puts("\nИсходный массив:");
    print_matrix(matrix, rows, cols);

    puts("\n--- Результаты ---");
    printf("1) Ровно одна пара равных элементов: %s.\n", pairs == 1 ? "да" : "нет");

    printf("2) Строки с чередованием знаков:");
    for (int i = 0; i < rows; i++)
        if (alt(*(matrix + i), cols))
        {
            printf(" %d", i + 1);
            found = 1;
        }
    puts(found ? "." : " нет.");
}
int main()
{англанлналанлнл
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    double** matrix = NULL;
    int rows = 0, cols = 0, choice;

    printf("******************************************************************************\n");
    printf("* %-74s *\n", "");
    printf("* %-74s *\n", "Курсовой проект по дисциплине:");
    printf("* %-74s *\n", "    \"Основы программирования и алгоритмизации\"");
    printf("* %-74s *\n", "Тема: \"Реализация динамического многомерного массива\"");
    printf("* %-74s *\n", "Выполнил(а): Баранов А.Ю., группа бОТИ-262");
    printf("* %-74s *\n", "");
    printf("******************************************************************************\n");
    puts("\n*Программа проверит, есть ли в матрице ровно одна пара равных элементов\n"
        "  (равные значения могут быть в любых ячейках).\n"
        "*Также программа выведет номера строк, в которых знаки соседних\n"
        "  элементов чередуются: плюс, минус, плюс, минус и т.д.");

    do
    {
        puts("\n============== ГЛАВНОЕ МЕНЮ ==============\n"
            " 1 - Ввести массив с консоли\n"
            " 2 - Заполнить массив случайными числами\n"
            " 3 - Показать исходный массив\n"
            " 4 - Выполнить задание и вывести результаты\n"
            " 0 - Выход\n"
            "==========================================");
        printf("Ваш выбор: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
        case 2:
            for (int i = 0; i < rows; i++)
                free(*(matrix + i));
            free(matrix);

            printf("Число строк: ");
            scanf("%d", &rows);
            printf("Число столбцов: ");
            scanf("%d", &cols);

            matrix = (double**)malloc(rows * sizeof(double*));
            for (int i = 0; i < rows; i++)
                *(matrix + i) = (double*)malloc(cols * sizeof(double));

            if (choice == 1)
                fill_console(matrix, rows, cols);
            else
                fill_random(matrix, rows, cols);
            break;
        case 3:
            print_matrix(matrix, rows, cols);
            break;
        case 4:
            show_results(matrix, rows, cols);
            break;
        case 0:
            puts("Работа программы завершена.");
            break;
        }
    } while (choice != 0);

    for (int i = 0; i < rows; i++)
        free(*(matrix + i));
    free(matrix);
    return 0;
}
