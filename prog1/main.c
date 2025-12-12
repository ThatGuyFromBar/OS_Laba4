#include <stdio.h>
#include <stdlib.h>
#include "../lib/contract.h"
#include <string.h>

// Программа 1

int main() {
    char input[256];
    printf("Program 1 (static linking)\n");
    printf("Commands:\n");
    printf("1 <number> - convert to binary\n");
    printf("2 <num1> <num2> ... <numN> - sort array\n");
    printf("Enter command: ");

    while (fgets(input, sizeof(input), stdin)) {
        if (input[0] == '1') {
            long x;
            if (sscanf(input + 1, "%ld", &x) == 1) {
                char* res = translation(x);
                printf("Result: %s\n", res);
                free(res);
            }
        } else if (input[0] == '2') {
            int arr[100];  // Статический буфер для простоты
            int count = 0;
            
            // Создаем копию строки для работы
            char work_input[256];
            strcpy(work_input, input + 1);
            
            char* token = strtok(work_input, " \t\n");
            
            // Читаем все числа
            while (token != NULL) {
                if (count < 100) {
                    arr[count++] = atoi(token);
                }
                token = strtok(NULL, " \t\n");
            }
            
            if (count > 0) {
                int* sorted = sort(arr, count);
                printf("Sorted: ");
                for (int i = 0; i < count; i++) {
                    printf("%d ", sorted[i]);
                }
                printf("\n");
                free(sorted);
            } else {
                printf("No numbers provided for sorting\n");
            }
        } else {
            printf("Unknown command\n");
        }
        printf("Enter command: ");
    }
    return 0;
}