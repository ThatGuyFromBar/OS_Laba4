#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "contract.h"

char* translation(long x) {
    if (x == 0) {
        char* result = malloc(2);
        result[0] = '0';
        result[1] = '\0';
        return result;
    }

    int sign = (x < 0) ? -1 : 1;
    unsigned long n = (x < 0) ? -x : x;

    char buffer[65];
    int index = 64;
    buffer[index--] = '\0';

    do {
        buffer[index--] = '0' + (n % 3);
        n /= 3;
    } while (n > 0);

    if (sign == -1) {
        buffer[index--] = '-';
    }

    char* result = malloc(65 - index);
    strcpy(result, &buffer[index + 1]);
    return result;
}

void quicksort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi = i + 1;

        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int* sort(int* array, int size) {
    if (size <= 0 || array == NULL) return NULL;

    int* result = malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        result[i] = array[i];
    }

    quicksort(result, 0, size - 1);
    return result;
}