#ifndef ARRAYS_H
#define ARRAYS_H

/* ===== 1. ЛР13 классная (файл 1: float A[N], замена нулей) ===== */
void replace_zeros(float a[], int n);

/* ===== 2. ЛР13 домашка (файл 2: max_avg, вариант 30) ===== */
double max_avg_neighbors(const int a[], int n);

/* ===== 3. ЛР14 классная (файл 3: z1..z5, print_bytes) ===== */
void print_bytes(const void* ptr, size_t size);

/* ===== 4. ЛР14 домашка (файл 4: compress_runs, вариант 30) ===== */
int compress_runs(int arr[], int n);
void print_int_array(const int arr[], int n);

/* ===== 5. ЛР17 классная (файл 5: task2.c) ===== */
double calc(double x);
double* fill_array(double* ptr_array, int size);
double* transform_array(double* ptr_array, int size);
int print_array(double* ptr_array, int size);
double range_sum(double* ptr_array, int begin, int end);
int locate_value(double* ptr_array, int n, double element);
int find_min_pos(double* ptr_array, int n);

/* ===== 6. ЛР17 домашка (файл 6: slice_array, вариант 30) ===== */
typedef int (*cond_t)(int);
int* slice_array(const int* src, size_t n, cond_t start_cond,
    cond_t stop_cond, size_t* out_size);
int start_cond(int x);
int stop_cond(int x);

#endif