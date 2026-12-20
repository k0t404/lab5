#include "contracts.h"

int GCF(int A, int B)
{
    for (int divisor = A < B ? A : B; divisor > 1; --divisor) {
        if (A % divisor == 0 && B % divisor == 0) {
            return divisor;
        }
    }
    return 1;
}

static int partition(int *values, int left, int right)
{
    int pivot = values[left + (right - left) / 2];
    int i = left - 1;
    int j = right + 1;

    for (;;) {
        do {
            ++i;
        } while (values[i] < pivot);
        do {
            --j;
        } while (values[j] > pivot);
        if (i >= j) {
            return j;
        }
        int temp = values[i];
        values[i] = values[j];
        values[j] = temp;
    }
}

static void quicksort(int *values, int left, int right)
{
    while (left < right) {
        int middle = partition(values, left, right);
        if (middle - left < right - middle) {
            quicksort(values, left, middle);
            left = middle + 1;
        } else {
            quicksort(values, middle + 1, right);
            right = middle;
        }
    }
}

int *Sort(int *array)
{
    quicksort(array + 1, 0, array[0] - 1);
    return array;
}
