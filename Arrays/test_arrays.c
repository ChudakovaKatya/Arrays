#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "arrays.h"

/**
 * Назначение: проверить функции обработки массивов.
 * Параметров нет.
 * Возвращает 0, если пройдены все тесты, иначе 1.
 */
int main(void)
{
    int passed = 0;
    size_t sz;
    int* r;
    float f[4];
    int a[] = { 3, 3, 2, 2, 2, 5 };
    int b[] = { 1, 2, 3 };
    int c[] = { -1, 2, 3, 0, 5 };
    int d[] = { -1, -2, -3 };
    int e[] = { 1, 2, 3 };
    int g[] = { 1, 0, 2, 3 };
    double x[3];
    double y[] = { -1.0, 2.0, 0.0, 3.0 };
    double* t;

    /* 1. replace_zeros */
    f[0] = 0.0f; f[1] = 2.5f; f[2] = 0.0f; f[3] = -1.0f;
    replace_zeros(f, 4);
    passed += (f[0] == 1.0f && f[1] == 2.5f &&
        f[2] == 3.0f && f[3] == -1.0f);

    /* 2. max_avg_neighbors */
    {
        int m1[] = { 1, 2, 3, 4 };
        passed += (fabs(max_avg_neighbors(m1, 4) - 3.5) < 1e-9);
        int m2[] = { 10, 0, 0, 10 };
        passed += (fabs(max_avg_neighbors(m2, 4) - 5.0) < 1e-9);
    }

    /* 3. calc / fill_array / transform_array */
    passed += (fabs(calc(0.0) - (-1.0)) < 1e-9);
    passed += (fabs(calc(1.0) - 0.0) < 1e-9);
    passed += (fabs(calc(2.0) - 3.0) < 1e-9);

    fill_array(x, 3);
    passed += (fabs(x[0] - calc(0.0)) < 1e-9 &&
        fabs(x[2] - calc(2.0)) < 1e-9);

    t = transform_array(y, 4);
    passed += (t != NULL && t[0] == 0.0 && t[1] == 2.0 &&
        t[2] == 0.0 && t[3] == 3.0);
    free(t);

    /* 4. range_sum / locate_value / find_min_pos */
    {
        double z[] = { 1.0, 2.0, 3.0, 4.0 };
        passed += (fabs(range_sum(z, 0, 3) - 10.0) < 1e-9);
        passed += (fabs(range_sum(z, 1, 2) - 5.0) < 1e-9);
        passed += (locate_value(z, 4, 3.0) == 2);
        passed += (locate_value(z, 4, 9.0) == -1);
        passed += (find_min_pos(z, 4) == 0);

        double w[] = { 5.0, -1.0, 7.0 };
        passed += (find_min_pos(w, 3) == 1);
    }

    /* 5. compress_runs */
    passed += (compress_runs(a, 6) == 3 && a[0] == 6 &&
        a[1] == 6 && a[2] == 5);
    passed += (compress_runs(b, 3) == 3 && b[0] == 1 &&
        b[1] == 2 && b[2] == 3);

    /* 6. slice_array */
    sz = 0;
    r = slice_array(c, 5, start_cond, stop_cond, &sz);
    passed += (r != NULL && sz == 3 && r[0] == 2 &&
        r[1] == 3 && r[2] == 0);
    free(r);

    r = slice_array(d, 3, start_cond, stop_cond, &sz);
    passed += (r == NULL && sz == 0);
    free(r);

    r = slice_array(e, 3, start_cond, stop_cond, &sz);
    passed += (r == NULL && sz == 0);
    free(r);

    r = slice_array(g, 4, start_cond, stop_cond, &sz);
    passed += (r != NULL && sz == 2 && r[0] == 1 && r[1] == 0);
    free(r);

    printf("Passed: %d/22\n", passed);
    return passed != 22;
}