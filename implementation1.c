#include "contracts.h"

int GCF(int A, int B)
{
    while (B != 0) {
        int remainder = A % B;
        A = B;
        B = remainder;
    }
    return A;
}

int *Sort(int *array)
{
    int *values = array + 1;
    for (int end = array[0] - 1; end > 0; --end) {
        int swapped = 0;
        for (int i = 0; i < end; ++i) {
            if (values[i] > values[i + 1]) {
                int temp = values[i];
                values[i] = values[i + 1];
                values[i + 1] = temp;
                swapped = 1;
            }
        }
        if (!swapped) {
            break;
        }
    }
    return array;
}
