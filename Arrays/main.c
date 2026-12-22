#include "arrays.h"
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

/* Съедает остаток строки до перевода строки */
static void clear_input(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

/* ---------- 1. ЛР13 классная ---------- */
static void lr13_class(void)
{
    int n;
    printf("\n=== ЛР13: классная работа. Замена нулей на порядковый номер ===\n");
    printf("Введите длину массива (n): ");
    if (scanf("%d", &n) != 1 || n <= 0) { puts("error"); clear_input(); return; }
    clear_input();

    float* a = (float*)malloc((size_t)n * sizeof(float));
    if (a == NULL) { puts("error"); return; }

    printf("Введите %d вещественных:\n", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%f", &a[i]) != 1) { free(a); puts("error"); clear_input(); return; }
    }
    clear_input();

    float* orig = (float*)malloc((size_t)n * sizeof(float));
    if (orig == NULL) { free(a); puts("error"); return; }
    for (int i = 0; i < n; i++) orig[i] = a[i];

    replace_zeros(a, n);

    printf("\n%-8s | %-12s | %-12s\n", "Индекс", "Исходное", "Новое");
    printf("-------------------------------------------\n");
    for (int i = 0; i < n; i++)
        printf("%-8d | %-12.2f | %-12.2f\n", i + 1, orig[i], a[i]);

    free(orig);
    free(a);
}

/* ---------- 2. ЛР13 Домашняя работа ---------- */
static void lr13_home(void)
{
    int n;
    printf("\n=== ЛР13: Домашняя работа. Наибольшее среднее двух соседних ===\n");
    printf("Введите длину массива (n): ");
    if (scanf("%d", &n) != 1 || n < 2) { puts("error"); clear_input(); return; }
    clear_input();

    int* a = (int*)malloc((size_t)n * sizeof(int));
    if (a == NULL) { puts("error"); return; }

    printf("Введите %d целых:\n", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { free(a); puts("error"); clear_input(); return; }
    }
    clear_input();

    printf("Наибольшее среднее двух соседних: %.2f\n", max_avg_neighbors(a, n));
    free(a);
}

/* ---------- 3. ЛР14 классная ---------- */
static void lr14_class(void)
{
    printf("\n=== ЛР14: классная работа. Указатели и побайтовый вывод ===\n");

    printf("\n[Задание 1] Размеры указателей и типов:\n");
    {
        char* pc; int* pi; double* pd;
        printf("sizeof(char*)   = %zu байт\n", sizeof(pc));
        printf("sizeof(int*)    = %zu байт\n", sizeof(pi));
        printf("sizeof(double*) = %zu байт\n", sizeof(pd));
        printf("sizeof(char)=%zu, sizeof(int)=%zu, sizeof(double)=%zu\n",
            sizeof(char), sizeof(int), sizeof(double));
    }

    printf("\n[Задание 2] Два указателя на одну переменную:\n");
    {
        float PI = 3.14159f, * p1, * p2;
        p1 = p2 = &PI;
        printf("По адресу p1=%p хранится *p1=%g\n", (void*)p1, *p1);
        printf("По адресу p2=%p хранится *p2=%g\n", (void*)p2, *p2);
    }

    printf("\n[Задание 3] Смещение указателя при инкременте/декременте:\n");
    {
        int* pa, x = 5;
        pa = &x;
        printf("int:    pa=%p, *pa=%d\n", (void*)pa, *pa);
        pa++;
        printf("int:    pa=%p, *pa=%d\n", (void*)pa, *pa);
        pa--;
        printf("int:    pa=%p, *pa=%d\n", (void*)pa, *pa);

        double dd = 1.5, * pdd = &dd;
        printf("double: pdd=%p\n", (void*)pdd);
        pdd++; printf("double: pdd=%p\n", (void*)pdd);
        pdd--;

        char c = 'A', * pcc = &c;
        printf("char:   pcc=%p\n", (void*)pcc);
        pcc++; printf("char:   pcc=%p\n", (void*)pcc);
        pcc--;

        long double ld = 1.0L, * pld = &ld;
        printf("long double: pld=%p\n", (void*)pld);
        pld++; printf("long double: pld=%p\n", (void*)pld);
        pld--;

        unsigned short us = 1, * pus = &us;
        printf("unsigned short: pus=%p\n", (void*)pus);
        pus++; printf("unsigned short: pus=%p\n", (void*)pus);
        pus--;

        _Bool b = 1, * pb = &b;
        printf("_Bool:  pb=%p\n", (void*)pb);
        pb++; printf("_Bool:  pb=%p\n", (void*)pb);
        pb--;
    }

    printf("\n[Задание 4] Перемещение по массиву с помощью указателя:\n");
    {
        float array[10] = { 1.1f, 2.2f, 3.3f, 4.4f, 5.5f,
                            6.6f, 7.7f, 8.8f, 9.9f, 10.10f };
        float* ptr_a;
        printf("array      = %p\n", (void*)array);
        printf("&array[0]  = %p\n", (void*)&array[0]);
        printf("&array     = %p\n", (void*)&array);

        ptr_a = array;
        printf("ptr_a = %p, *ptr_a = %.2f\n", (void*)ptr_a, *ptr_a);
        ptr_a++;
        printf("ptr_a++  -> %p, *ptr_a = %.2f\n", (void*)ptr_a, *ptr_a);
        ptr_a = ptr_a + 4;
        printf("ptr_a+4  -> %p, *ptr_a = %.2f\n", (void*)ptr_a, *ptr_a);
        ptr_a = ptr_a - 2;
        printf("ptr_a-2  -> %p, *ptr_a = %.2f\n", (void*)ptr_a, *ptr_a);

        printf("Прямой проход (шаг 2):\n");
        for (ptr_a = array; ptr_a < array + 10; ptr_a += 2)
            printf("%p -> %.2f\n", (void*)ptr_a, *ptr_a);

        printf("Обратный проход:\n");
        ptr_a = array + 10;
        while (ptr_a > array) {
            ptr_a--;
            printf("%p -> %.2f\n", (void*)ptr_a, *ptr_a);
        }
    }

    printf("\n[Задание 5] Побайтовый вывод:\n");
    {
        int i = 12345;
        float f = 12345.0f;
        double d = 12345.0;
        printf("=== int ===\n");     print_bytes(&i, sizeof(i));
        printf("\n=== float ===\n"); print_bytes(&f, sizeof(f));
        printf("\n=== double ===\n");print_bytes(&d, sizeof(d));
    }
}

/* ---------- 4. ЛР14 Домашняя работа ---------- */
static void lr14_home(void)
{
    int n;
    printf("\n=== ЛР14: Домашняя работа. Слияние соседних одинаковых значений ===\n");
    printf("Введите длину массива (n): ");
    if (scanf("%d", &n) != 1 || n <= 0) { puts("error"); clear_input(); return; }
    clear_input();

    int* a = (int*)malloc((size_t)n * sizeof(int));
    if (a == NULL) { puts("error"); return; }

    printf("Введите %d целых:\n", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &a[i]) != 1) { free(a); puts("error"); clear_input(); return; }
    }
    clear_input();

    printf("Исходный массив: ");
    print_int_array(a, n);

    int new_n = compress_runs(a, n);
    printf("После слияния: ");
    print_int_array(a, new_n);
    printf("Новая длина = %d\n", new_n);

    free(a);
}

/* ---------- 5. ЛР17 классная ---------- */
static void lr17_class(void)
{
    int n;
    printf("\n=== ЛР17: классная работа. Динамический массив и указатели ===\n");
    printf("Массив заполняется значениями функции f(x)=x^2-cos^2(pi*x) "
        "на отрезке [0; 2] с шагом 2/(n-1).\n");
    printf("Преобразование: положительные элементы остаются, "
        "отрицательные и нулевые заменяются на 0.\n");
    printf("Введите длину массива (n): ");
    if (scanf("%d", &n) != 1 || n <= 0) { puts("error"); clear_input(); return; }
    clear_input();

    double* a = (double*)malloc((size_t)n * sizeof(double));
    if (a == NULL) { puts("error"); return; }

    fill_array(a, n);
    printf("\n[Задание] Исходный массив:\n");
    print_array(a, n);

    double* b = transform_array(a, n);
    if (b == NULL) { free(a); puts("error"); return; }
    printf("\n[Задание] Массив после преобразования:\n");
    print_array(b, n);

    printf("\n[Задание] Сумма элементов на отрезке.\n");
    int l, r;
    printf("Введите l и r (0 <= l <= r < %d): ", n);
    if (scanf("%d %d", &l, &r) == 2 && l >= 0 && r < n && l <= r)
        printf("Сумма = %.4f\n", range_sum(a, l, r));
    else puts("Некорректный диапазон");
    clear_input();

    printf("\n[Задание] Поиск первого вхождения заданного числа.\n");
    double x;
    printf("Искомое значение: ");
    if (scanf("%lf", &x) == 1)
        printf("Индекс = %d\n", locate_value(a, n, x));
    clear_input();

    printf("\n[Задание] Индекс минимального элемента.\n");
    printf("Для исходного массива: %d\n", find_min_pos(a, n));
    printf("Для преобразованного массива: %d\n", find_min_pos(b, n));

    free(a); free(b);
}

/* ---------- 6. ЛР17 Домашняя работа ---------- */
static void lr17_home(void)
{
    size_t n;
    printf("\n=== ЛР17: Домашняя работа. Универсальный срез по условиям ===\n");
    printf("Программа берёт элементы массива и складывает их в новый массив,\n");
    printf("начиная с первого положительного числа (x > 0) и заканчивая\n");
    printf("первым нулём (x == 0) включительно.\n");

    printf("\nВведите длину массива (n): ");
    if (scanf("%zu", &n) != 1 || n == 0) { puts("error"); clear_input(); return; }
    clear_input();

    int* src = (int*)malloc(n * sizeof(int));
    if (src == NULL) { puts("error"); return; }

    printf("Введите %zu целых:\n", n);
    for (size_t i = 0; i < n; i++) {
        if (scanf("%d", &src[i]) != 1) { free(src); puts("error"); clear_input(); return; }
    }
    clear_input();

    size_t out_size = 0;
    int* r = slice_array(src, n, start_cond, stop_cond, &out_size);
    if (r != NULL) {
        printf("Результат (%zu элементов): ", out_size);
        for (size_t i = 0; i < out_size; i++) printf("%d ", r[i]);
        printf("\n");
        free(r);
    }
    else {
        printf("Подходящих элементов не найдено (NULL, размер = %zu)\n", out_size);
    }

    free(src);
}

/* ---------- Главное меню ---------- */
int main(void)
{
    setlocale(LC_CTYPE, "RUS");

    int mode = -1;
    int running = 1;

    while (running == 1) {
        printf("\n=== Главное меню ===\n"
            "1 - ЛР13: классная работа\n"
            "2 - ЛР13: Домашняя работа\n"
            "3 - ЛР14: классная работа\n"
            "4 - ЛР14: Домашняя работа\n"
            "5 - ЛР17: классная работа\n"
            "6 - ЛР17: Домашняя работа\n"
            "0 - выход\n"
            "> ");

        if (scanf("%d", &mode) != 1) { puts("error"); running = 0; }
        else {
            clear_input();
            if (mode == 0) { puts("Выход."); running = 0; }
            else if (mode == 1) lr13_class();
            else if (mode == 2) lr13_home();
            else if (mode == 3) lr14_class();
            else if (mode == 4) lr14_home();
            else if (mode == 5) lr17_class();
            else if (mode == 6) lr17_home();
            else puts("Нет такого пункта");
        }
    }
    return 0;
}