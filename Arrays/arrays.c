#define _USE_MATH_DEFINES
#include "arrays.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* ===== 1. ЛР13 классная ===== */
void replace_zeros(float a[], int n)
{
    for (int i = 0; i < n; i++)
        if (a[i] == 0.0f)
            a[i] = (float)(i + 1);
}

/* ===== 2. ЛР13 домашка ===== */
double max_avg_neighbors(const int a[], int n)
{
    double max_avg = (a[0] + a[1]) / 2.0;
    for (int i = 0; i < n - 1; i++) {
        double avg = (a[i] + a[i + 1]) / 2.0;
        if (avg > max_avg) max_avg = avg;
    }
    return max_avg;
}

/* ===== 3. ЛР14 классная ===== */
void print_bytes(const void* ptr, size_t size)
{
    const unsigned char* p = (const unsigned char*)ptr;
    printf("Адрес: %p\n", ptr);
    for (size_t i = 0; i < size; i++)
        printf("  байт[%zu] (адрес %p) = 0x%02X\n",
            i, (const void*)(p + i), p[i]);
}

/* ===== 4. ЛР14 домашка ===== */
int compress_runs(int arr[], int n)
{
    int write = 0, i = 0;
    while (i < n) {
        int value = arr[i];
        long long sum = 0;
        while (i < n && arr[i] == value) { sum += value; i++; }
        arr[write++] = (int)sum;
    }
    return write;
}

void print_int_array(const int arr[], int n)
{
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}

/* ===== 5. ЛР17 классная ===== */
double calc(double x)
{
    double c = cos(M_PI * x);
    return x * x - c * c;
}

double* fill_array(double* ptr_array, int size)
{
    double step = 2.0 / (size - 1);
    for (int i = 0; i < size; i++)
        ptr_array[i] = calc(i * step);
    return ptr_array;
}

double* transform_array(double* ptr_array, int size)
{
    double* result = (double*)malloc((size_t)size * sizeof(double));
    if (result == NULL) return NULL;
    for (int i = 0; i < size; i++)
        result[i] = (ptr_array[i] > 0.0) ? ptr_array[i] : 0.0;
    return result;
}

int print_array(double* ptr_array, int size)
{
    if (ptr_array == NULL) return -1;
    for (int i = 0; i < size; i++)
        printf("  [%d] = %.4f\n", i, ptr_array[i]);
    return 0;
}

double range_sum(double* ptr_array, int begin, int end)
{
    double sum = 0.0;
    for (int i = begin; i <= end; i++) sum += ptr_array[i];
    return sum;
}

int locate_value(double* ptr_array, int n, double element)
{
    for (int i = 0; i < n; i++)
        if (fabs(ptr_array[i] - element) < 1e-4) return i;
    return -1;
}

int find_min_pos(double* ptr_array, int n)
{
    int index_min = 0;
    for (int i = 1; i < n; i++)
        if (ptr_array[i] < ptr_array[index_min]) index_min = i;
    return index_min;
}

/* ===== 6. ЛР17 домашка ===== */
int start_cond(int x) { return x > 0; }
int stop_cond(int x) { return x == 0; }

int* slice_array(const int* src, size_t n, cond_t start_cond,
    cond_t stop_cond, size_t* out_size)
{
    if (src == NULL || start_cond == NULL || stop_cond == NULL || out_size == NULL)
        return NULL;

    *out_size = 0;
    int* result = NULL;
    size_t capacity = 0, size = 0;
    int collecting = 0;

    for (size_t i = 0; i < n; i++) {
        if (!collecting) {
            if (start_cond(src[i])) collecting = 1;
            else continue;
        }
        if (size == capacity) {
            size_t new_capacity = (capacity == 0) ? 1 : capacity * 2;
            int* tmp = (int*)realloc(result, new_capacity * sizeof(int));
            if (tmp == NULL) { free(result); *out_size = 0; return NULL; }
            result = tmp; capacity = new_capacity;
        }
        result[size++] = src[i];
        if (stop_cond(src[i])) break;
    }

    if (size == 0) { free(result); *out_size = 0; return NULL; }
    if (size < capacity) {
        int* tmp = (int*)realloc(result, size * sizeof(int));
        if (tmp != NULL) result = tmp;
    }
    *out_size = size;
    return result;
}