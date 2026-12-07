
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

// Заполнение массива случайными числами
void full_array(int* ptrarr, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        ptrarr[i] = rand() % 100;
    }
}

// Вывод массива
void print_array(int* ptrarr, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        printf("%d ", ptrarr[i]);
    }

    printf("\n");
}

// Пузырьковая сортировка
void sort_bubble(int* ptrarr, int n)
{
    int i, j, temp;

    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - 1 - i; j++)
        {
            if (ptrarr[j] > ptrarr[j + 1])
            {
                temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

// Шейкерная сортировка
void sort_kokteil(int* ptrarr, int n)
{
    int left = 0;
    int right = n - 1;
    int i, temp;

    while (left < right)
    {
        // Проход слева направо
        for (i = left; i < right; i++)
        {
            if (ptrarr[i] > ptrarr[i + 1])
            {
                temp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = temp;
            }
        }

        right--;

        // Проход справа налево
        for (i = right; i > left; i--)
        {
            if (ptrarr[i - 1] > ptrarr[i])
            {
                temp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = temp;
            }
        }

        left++;
    }
}

// Сортировка простым выбором
void sort_select(int* ptrarr, int n)
{
    int i, j, min, temp;

    for (i = 0; i < n - 1; i++)
    {
        min = i;

        for (j = i + 1; j < n; j++)
        {
            if (ptrarr[j] < ptrarr[min])
            {
                min = j;
            }
        }

        temp = ptrarr[i];
        ptrarr[i] = ptrarr[min];
        ptrarr[min] = temp;
    }
}

// Сортировка вставками
void sort_insert(int* ptrarr, int n)
{
    int i, j, key;

    for (i = 1; i < n; i++)
    {
        key = ptrarr[i];
        j = i - 1;

        while (j >= 0 && ptrarr[j] > key)
        {
            ptrarr[j + 1] = ptrarr[j];
            j--;
        }

        ptrarr[j + 1] = key;
    }
}

int main()
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int n, i;
    int* arr;
    int* copy;

    printf("Введите размер массива: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Размер массива должен быть больше нуля!\n");
        return 1;
    }

    arr = (int*)malloc(n * sizeof(int));
    copy = (int*)malloc(n * sizeof(int));

    if (arr == NULL || copy == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        free(arr);
        free(copy);
        return 1;
    }

    full_array(arr, n);

    printf("\nИсходный массив:\n");
    print_array(arr, n);

    // Пузырьковая сортировка
    for (i = 0; i < n; i++)
        copy[i] = arr[i];

    sort_bubble(copy, n);
    printf("\nПузырьковая сортировка:\n");
    print_array(copy, n);

    // Шейкерная сортировка
    for (i = 0; i < n; i++)
        copy[i] = arr[i];

    sort_kokteil(copy, n);
    printf("\nШейкерная сортировка:\n");
    print_array(copy, n);

    // Сортировка выбором
    for (i = 0; i < n; i++)
        copy[i] = arr[i];

    sort_select(copy, n);
    printf("\nСортировка простым выбором:\n");
    print_array(copy, n);

    // Сортировка вставками
    for (i = 0; i < n; i++)
        copy[i] = arr[i];

    sort_insert(copy, n);
    printf("\nСортировка вставками:\n");
    print_array(copy, n);

    free(arr);
    free(copy);

    return 0;
}
