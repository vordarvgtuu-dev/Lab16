#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Функции для Задания 1 и Задания 2
double* fill_func(double* arr, int n);

double* calc_func(double* arr, int n);
int show_arr(double* arr, int n);
int remove_neg(double* arr, int n);
double* add_after_pos(double* arr, int* n, double val);

// Функции для ДЗ (Вариант 6)
double* fill_rand(int n, double min_v, double max_v);
double max3(double x, double y, double z);
double* build_d(double* a, int na, double* b, int nb, double* c, int nc, int nd);

int main() {
    int n, na, nb, nc, nd;
    double* arr1, * arr2, * rand_arr;
    double* a, * b, * c, * d;

    system("chcp 1251 > nul");
    srand((unsigned)time(NULL));

    // ЗАДАНИЕ 1
    printf("ЗАДАНИЕ 1\n");
    printf("Введите размер массива: ");
    scanf("%d", &n);

    arr1 = (double*)malloc(n * sizeof(double));
    if (arr1 == NULL) {
        puts("Ошибка памяти");
        return -1;
    }

    fill_func(arr1, n);
    arr2 = calc_func(arr1, n);
    if (arr2 == NULL) {
        free(arr1);
        puts("Ошибка памяти");
        return -1;
    }

    printf("Исходный массив:\n");
    show_arr(arr1, n);
    printf("Преобразованный массив:\n");
    show_arr(arr2, n);

    free(arr1);
    free(arr2);

    // ЗАДАНИЕ 2 (Вариант 6)
    printf("\n ЗАДАНИЕ 2 (Вариант 6) \n");
    rand_arr = fill_rand(n, -1.0, 1.0);
    if (rand_arr == NULL) {
        puts("Ошибка памяти");
        return -1;
    }

    printf("Случайный массив [-1; 1]:\n");
    show_arr(rand_arr, n);

    // 2.1. Удаление всех отрицательных элементов
    n = remove_neg(rand_arr, n);
    printf("\nПосле удаления отрицательных (2.1):\n");
    show_arr(rand_arr, n);

    // 2.2. Вставка -999 после каждого положительного элемента
    rand_arr = add_after_pos(rand_arr, &n, -999.0);
    printf("\nПосле вставки -999 после положительных (2.2):\n");
    show_arr(rand_arr, n);

    free(rand_arr);

    // ДОМАШНЕЕ ЗАДАНИЕ (Вариант 6)
    printf("\n ДЗ (Вариант 6) \n");
    printf("Введите размеры массивов a, b и c: ");
    scanf("%d %d %d", &na, &nb, &nc);

    a = fill_rand(na, -10.0, 10.0);
    b = fill_rand(nb, -10.0, 10.0);
    c = fill_rand(nc, -10.0, 10.0);

    if (a == NULL || b == NULL || c == NULL) {
        puts("Ошибка памяти");
        return -1;
    }

    nd = na;
    if (nb > nd) nd = nb;
    if (nc > nd) nd = nc;

    d = build_d(a, na, b, nb, c, nc, nd);
    if (d == NULL) {
        puts("Ошибка памяти");
        return -1;
    }

    printf("Массив a: ");
    show_arr(a, na);
    printf("Массив b: ");
    show_arr(b, nb);
    printf("Массив c: ");
    show_arr(c, nc);
    printf("Массив d (максимумы): ");
    show_arr(d, nd);

    free(a);
    free(b);
    free(c);
    free(d);

    return 0;
}

// Заполнение массива значениями функции (Задание 1)
double* fill_func(double* arr, int n) {
    for (int i = 0; i < n; i++) {
        double x = 0.5 + i * 0.2;
        arr[i] = x * x - 2.0; // при необходимости замените на формулу из своей лабы 11/14
    }
    return arr;
}

// Преобразование элементов массива в новый массив (Задание 1)
double* calc_func(double* arr, int n) {
    double* res = (double*)malloc(n * sizeof(double));
    if (res == NULL) return NULL;
    for (int i = 0; i < n; i++) {
        res[i] = arr[i] * 2.0; // при необходимости замените на правило из своей лабы 11/14
    }
    return res;
}

// Вывод элементов массива на экран
int show_arr(double* arr, int n) {
    if (n == 0) {
        printf("Массив пуст\n");
        return 0;
    }
    for (int i = 0; i < n; i++) {
        printf("%.2f  ", arr[i]);
    }
    printf("\n");
    return n;
}

// 2.1 (Вариант 6): Удаление всех отрицательных элементов
int remove_neg(double* arr, int n) {
    int i = 0;
    while (i < n) {
        if (arr[i] < 0.0) {
            for (int j = i; j < n - 1; j++) {
                arr[j] = arr[j + 1];
            }
            n--; // уменьшаем размер, индекс i не увеличиваем, чтобы проверить сдвинутый элемент
        }
        else {
            i++;
        }
    }
    return n;
}

// 2.2 (Вариант 6): Вставка val (-999) после каждого положительного элемента
double* add_after_pos(double* arr, int* n, double val) {
    int count_pos = 0;
    for (int i = 0; i < *n; i++) {
        if (arr[i] > 0.0) {
            count_pos++;
        }
    }

    if (count_pos == 0) {
        return arr;
    }

    // Расширяем массив на количество положительных элементов
    double* temp = (double*)realloc(arr, (*n + count_pos) * sizeof(double));
    if (temp == NULL) {
        return arr;
    }
    arr = temp;

    int i = 0;
    while (i < *n) {
        if (arr[i] > 0.0) {
            for (int j = *n; j > i + 1; j--) {
                arr[j] = arr[j - 1];
            }
            arr[i + 1] = val;
            (*n)++;
            i += 2; // перепрыгиваем через сам положительный элемент и вставленное -999
        }
        else {
            i++;
        }
    }
    return arr;
}

// Создание массива случайных чисел от min_v до max_v
double* fill_rand(int n, double min_v, double max_v) {
    double* arr = (double*)malloc(n * sizeof(double));
    if (arr == NULL) return NULL;
    for (int i = 0; i < n; i++) {
        arr[i] = min_v + (max_v - min_v) * ((double)rand() / RAND_MAX);
    }
    return arr;
}

// Поиск максимума из трёх чисел
double max3(double x, double y, double z) {
    double m = x;
    if (y > m) m = y;
    if (z > m) m = z;
    return m;
}

// ДЗ (Вариант 6): Формирование массива d с циклическим перебором a, b, c
double* build_d(double* a, int na, double* b, int nb, double* c, int nc, int nd) {
    double* d = (double*)malloc(nd * sizeof(double));
    if (d == NULL) return NULL;

    int ia = 0, ib = 0, ic = 0;
    for (int i = 0; i < nd; i++) {
        d[i] = max3(a[ia], b[ib], c[ic]);

        ia++;
        if (ia == na) ia = 0;

        ib++;
        if (ib == nb) ib = 0;

        ic++;
        if (ic == nc) ic = 0;
    }
    return d;
}