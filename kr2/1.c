#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>

// ввод элементов с консоли
int fill_console(double** matrix, int rows, int cols);

// Заполнение случайными числами
int fill_random(double** matrix, int rows, int cols);

// Вывод массива
int print_matrix(double** matrix, int rows, int cols);


//число пар равных элементов
int count_pairs(double** matrix, int rows, int cols, double* pair_value);

// Проверка чередования знаков в строке
int alt(double* row, int cols);

int main()
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));   

    double** matrix = NULL;   
    int rows = 0, cols = 0;   
    int choice;               
    int filled;               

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
            printf("Число строк: ");
            scanf("%d", &rows);
            printf("Число столбцов: ");
            scanf("%d", &cols);

            
            matrix = (double**)malloc(rows * sizeof(double*));        
            *matrix = (double*)malloc(rows * cols * sizeof(double));  
            for (int i = 1; i < rows; i++)
                *(matrix + i) = *matrix + i * cols;   

            if (choice == 1)
                filled = fill_console(matrix, rows, cols);
            else
                filled = fill_random(matrix, rows, cols);
            printf("Заполнено элементов: %d\n", filled);
            break;

        case 3:
            print_matrix(matrix, rows, cols);
            break;

        case 4:
        {
            double pair_value;   // значение элем
            int found = 0;       
            int pairs = count_pairs(matrix, rows, cols, &pair_value); 

            puts("\nИсходный массив:");
            print_matrix(matrix, rows, cols);

            puts("\n--- Результаты ---");
            if (pairs == 1)
                printf("1) Ровно одна пара равных элементов: да (элемент %.2f).\n", pair_value);
            else
                puts("1) Ровно одна пара равных элементов: нет.");

            printf("2) Строки с чередованием знаков:");
            for (int i = 0; i < rows; i++)
                if (alt(*(matrix + i), cols)) 
                {
                    printf(" %d", i + 1);
                    found = 1;
                }
            puts(found ? "." : " нет.");
            break;
        }

        case 0:
            puts("Работа программы завершена.");
            break;
        }
    } while (choice != 0); 

    if (rows > 0)
    {
        free(*matrix);
        free(matrix);
    }
    return 0;
}
// Ввод элементов с консоли 
int fill_console(double** matrix, int rows, int cols)
{
    int count = 0;   

    puts("Введите элементы по строкам. Дробная часть через запятую.");
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            count += scanf("%lf", *(matrix + i) + j);  
    return count;
}
// Заполнение массива случайными числами 
int fill_random(double** matrix, int rows, int cols)
{
    double low, high;   
    int count = 0;      

    printf("Нижняя и верхняя границы значений: ");
    scanf("%lf %lf", &low, &high);

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
        {
            *(*(matrix + i) + j) = floor((low + (double)rand() / RAND_MAX * (high - low)) * 10 + 0.5) / 10;
            count++;
        }
    return count;
}
//вывод
int print_matrix(double** matrix, int rows, int cols)
{
    int count = 0;   

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            printf("%9.2f", matrix[i][j]);   
            count++;
        }
        printf("\n");
    }
    return count;
}
// Подсчёт пар равных элементов по всему массиву
int count_pairs(double** matrix, int rows, int cols, double* pair_value)
{
    int pairs = 0;               
    int total = rows * cols;      
    double* flat = *matrix;      

    // p и q - номера двух сравниваемых элементов; q > p, чтобы каждую пару проверить один раз;
    // условие pairs < 2 прекращает перебор, когда ответ уже известен
    for (int p = 0; p < total - 1 && pairs < 2; p++)
        for (int q = p + 1; q < total && pairs < 2; q++)
            if (*(flat + p) == *(flat + q))
            {
                pairs++;
                *pair_value = *(flat + p);
            }
    return pairs;
}

// Проверка чередования знаков в строке.
// row - указатель на первый элемент строки, cols - число элементов.
// Возвращает 1, если знаки соседних элементов чередуются, иначе 0.
int alt(double* row, int cols)
{
    int result = 1;

    for (int j = 1; j < cols && result; j++)
        result = (*(row + j - 1) > 0) != (*(row + j) > 0);
    return result;
}