
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

// Количество алгоритмов и типов массивов
#define SORTS 4
#define TYPES 4
#define SIZES 3

// Формирование случайного массива
int* full_array(int* ptrarr, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        ptrarr[i] = rand() % 100000;
    }

    return ptrarr;
}

// Вывод массива
int put_array(int* ptrarr, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        printf("%d ", ptrarr[i]);
    }

    printf("\n");

    return 0;
}

// Перемешивание элементов массива
void shuffle_array(int* arr, int n)
{
    int i, j, temp;

    for (i = n - 1; i > 0; i--)
    {
        j = rand() % (i + 1);

        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// 1. Пузырьковая сортировка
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

// 2. Шейкерная сортировка
void sort_kokteil(int* ptrarr, int n)
{
    int left = 0;
    int right = n - 1;
    int i, temp;
    int swapped;

    while (left < right)
    {
        swapped = 0;

        // Проход слева направо
        for (i = left; i < right; i++)
        {
            if (ptrarr[i] > ptrarr[i + 1])
            {
                temp = ptrarr[i];
                ptrarr[i] = ptrarr[i + 1];
                ptrarr[i + 1] = temp;
                swapped = 1;
            }
        }

        right--;

        if (swapped == 0)
            break;

        swapped = 0;

        // Проход справа налево
        for (i = right; i > left; i--)
        {
            if (ptrarr[i - 1] > ptrarr[i])
            {
                temp = ptrarr[i - 1];
                ptrarr[i - 1] = ptrarr[i];
                ptrarr[i] = temp;
                swapped = 1;
            }
        }

        left++;

        if (swapped == 0)
            break;
    }
}

// 3. Сортировка простым выбором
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

// 4. Сортировка вставками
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

// Генерация частично отсортированного массива
// 75% элементов остаются на своих местах
void partial_array(int* arr, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        arr[i] = i;
    }

    // Перемешиваем первые 25% элементов
    shuffle_array(arr, n / 4);
}

// Генерация обратно отсортированного массива
void reverse_array(int* arr, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        arr[i] = n - i;
    }
}

// Генерация почти отсортированного массива
// Каждый элемент находится не дальше 5 позиций
void almost_sorted_array(int* arr, int n)
{
    int i, j, temp;

    for (i = 0; i < n; i++)
    {
        arr[i] = i;
    }

    // Перемешиваем элементы внутри групп по 6
    for (i = 0; i < n; i += 6)
    {
        int end = i + 6;

        if (end > n)
            end = n;

        for (j = end - 1; j > i; j--)
        {
            int k = i + rand() % (j - i + 1);

            temp = arr[j];
            arr[j] = arr[k];
            arr[k] = temp;
        }
    }
}

// Генерация тестового массива нужного типа
void generate_array(int* arr, int n, int type)
{
    int i;

    switch (type)
    {
    case 0:
        full_array(arr, n);
        break;

    case 1:
        partial_array(arr, n);
        break;

    case 2:
        reverse_array(arr, n);
        break;

    case 3:
        almost_sorted_array(arr, n);
        break;
    }
}

// Копирование массива
void copy_array(int* source, int* destination, int n)
{
    int i;

    for (i = 0; i < n; i++)
    {
        destination[i] = source[i];
    }
}

// Выполнение выбранной сортировки
void run_sort(int* arr, int n, int sort)
{
    switch (sort)
    {
    case 0:
        sort_select(arr, n);
        break;

    case 1:
        sort_bubble(arr, n);
        break;

    case 2:
        sort_kokteil(arr, n);
        break;

    case 3:
        sort_insert(arr, n);
        break;
    }
}

int main()
{
    setlocale(LC_ALL, "RUS");
    srand((unsigned int)time(NULL));

    int sizes[SIZES] = { 100, 1000, 10000 };

    char* sort_names[SORTS] =
    {
        "Выбором",
        "Пузырьковая",
        "Коктельная",
        "Вставками"
    };

    char* type_names[TYPES] =
    {
        "Случайный",
        "Частичный",
        "Обратный",
        "Почти отсорт."
    };

    int repeats;
    int n, type, sort, r;
    int i;

    int* tests;
    int* work;

    clock_t t;
    double elapsed_time;

    double results[SORTS][TYPES][SIZES];

    printf("ЭКСПЕРИМЕНТ ПО СРАВНЕНИЮ АЛГОРИТМОВ СОРТИРОВКИ\n");
    printf("===============================================\n");

    // Перебор размеров массивов
    for (i = 0; i < SIZES; i++)
    {
        n = sizes[i];

        if (n == 10000)
            repeats = 10;
        else
            repeats = 50;

        printf("\nРазмер массива: %d\n", n);
        printf("Количество запусков: %d\n", repeats);

        // Выделение памяти для тестовых массивов
        tests = (int*)malloc(n * repeats * sizeof(int));
        work = (int*)malloc(n * repeats * sizeof(int));

        if (tests == NULL || work == NULL)
        {
            printf("Ошибка выделения памяти!\n");

            free(tests);
            free(work);

            return 1;
        }

        // Перебор типов исходных данных
        for (type = 0; type < TYPES; type++)
        {
            // Создание тестовых массивов
            for (r = 0; r < repeats; r++)
            {
                generate_array(&tests[r * n], n, type);
            }

            // Проверка каждым алгоритмом
            for (sort = 0; sort < SORTS; sort++)
            {
                // Копирование исходных данных
                for (r = 0; r < repeats; r++)
                {
                    copy_array(
                        &tests[r * n],
                        &work[r * n],
                        n
                    );
                }

                // Замер времени
                t = clock();

                for (r = 0; r < repeats; r++)
                {
                    run_sort(&work[r * n], n, sort);
                }

                elapsed_time =
                    (clock() - t) * 1.0 / CLOCKS_PER_SEC;

                // Среднее время одного запуска
                results[sort][type][i] =
                    elapsed_time / repeats;
            }
        }

        free(tests);
        free(work);
    }

    // Вывод результатов эксперимента
    printf("\n\nРЕЗУЛЬТАТЫ ЭКСПЕРИМЕНТА\n");
    printf("------------------------------------------------------------\n");

    printf("%-15s %-10s %-16s %-15s %-15s\n",
        "Алгоритм", "Размер", "Тип данных",
        "Время (с)", "Скорость");

    printf("------------------------------------------------------------\n");

    for (i = 0; i < SIZES; i++)
    {
        for (type = 0; type < TYPES; type++)
        {
            double min_time = results[0][type][i];

            // Поиск минимального времени
            for (sort = 1; sort < SORTS; sort++)
            {
                if (results[sort][type][i] < min_time)
                {
                    min_time = results[sort][type][i];
                }
            }

            // Вывод результатов
            for (sort = 0; sort < SORTS; sort++)
            {
                double relative_speed;

                if (results[sort][type][i] > 0)
                {
                    relative_speed =
                        min_time / results[sort][type][i];
                }
                else
                {
                    relative_speed = 0;
                }

                printf("%-15s %-10d %-16s %-15.8f %-15.3f\n",
                    sort_names[sort],
                    sizes[i],
                    type_names[type],
                    results[sort][type][i],
                    relative_speed);
            }

            printf("\n");
        }
    }

    printf("\nЭксперимент завершен!\n");

    return 0;
}
