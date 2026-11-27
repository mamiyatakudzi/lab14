#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define N 100

double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);
double find_max_abs_not_A(double* ptr_array, int n, double A);

int main(void)
{
    setlocale(LC_ALL, ".UTF-8");
    double array[N];
    int size;

    printf("введите размер массива (от 1 до 100) > ");
    scanf("%d", &size);

    if (size <= 0 || size > N)
    {
        printf("ошибка: некорректный размер массива\n");
        return 0;
    }

    printf("\n=== ЗАДАНИЕ 1 ===\n");
    full_elements(array, size);
    put_elements(array, size);

    calc_elements(array, size);
    put_elements(array, size);

    printf("\n=== ЗАДАНИЕ 2 ===\n");
    int begin, end;
    printf("Введите начальный и конечный индексы (begin и End от 0 до %d): ", size - 1);
    scanf("%d %d", &begin, &end);
    if (begin >= 0 && end < size && begin <= end)
    {
        printf("Сумма элементов от %d до %d = %.2lf\n", begin, end, sum_elements(array, begin, end));
    }

    double target;
    printf("Введите число для поиска: ");
    scanf("%lf", &target);
    int idx = find_element(array, size, target);
    printf("индекс элемента: %d\n", idx);

    printf("\n=== ЗАДАНИЕ 3 (Вариант 9) ===\n");
    double A;
    printf("Введите число A: ");
    scanf("%lf", &A);
    double max_val = find_max_abs_not_A(array, size, A);
    printf("Максимальное по модулю значение, не равное %.2lf: %.2lf\n", A, max_val);

    return 0;
}

double* full_elements(double* ptr_array, int n)
{
    double x0 = -5.0, xk = 5.0;
    double step = (n > 1) ? (xk - x0) / (n - 1) : 0;
    for (int i = 0; i < n; i++)
    {
        double x = x0 + i * step;
        ptr_array[i] = x * x - 4.0;
    }
    return ptr_array;
}

int put_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        printf("array[%d] = %.2lf\n", i, ptr_array[i]);
    }
    return 0;
}

double* calc_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
    {
        if ((int)ptr_array[i] % 2 == 0)
        {
            ptr_array[i] = 1.0;
        }
    }
    return ptr_array;
}

double sum_elements(double* ptr_array, int begin, int end)
{
    double sum = 0;
    for (int i = begin; i <= end; i++)
    {
        sum += ptr_array[i];
    }
    return sum;
}

int find_element(double* ptr_array, int n, double element)
{
    for (int i = 0; i < n; i++)
    {
        if (fabs(ptr_array[i] - element) < 0.001)
        {
            return i;
        }
    }
    return -1;
}

double find_max_abs_not_A(double* ptr_array, int n, double A)
{
    double max_abs = 0;
    int found = 0;
    for (int i = 0; i < n; i++)
    {
        if (fabs(ptr_array[i] - A) > 0.001)
        {
            if (!found || fabs(ptr_array[i]) > max_abs)
            {
                max_abs = fabs(ptr_array[i]);
                found = 1;
            }
        }
    }
    return max_abs;
}
