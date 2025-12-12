#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include <string.h>

// Программа 2

typedef char* (*translation_func)(long);
typedef int* (*sort_func)(int*, int);

void* handle = NULL;
translation_func translation = NULL;
sort_func sort = NULL;

int load_library(const char* libname) {
    if (handle) dlclose(handle);
    
    handle = dlopen(libname, RTLD_LAZY);
    if (!handle) {
        fprintf(stderr, "Error loading library: %s\n", dlerror());
        return 0;
    }
    
    translation = (translation_func)dlsym(handle, "translation");
    sort = (sort_func)dlsym(handle, "sort");
    
    if (!translation || !sort) {
        fprintf(stderr, "Error loading functions: %s\n", dlerror());
        dlclose(handle);
        return 0;
    }
    
    printf("Loaded %s\n", libname);
    return 1;
}

int main() {
    int current_lib = 1;
    
    if (!load_library("./lib/libimpl1.so")) {
        return 1;
    }
    
    char input[256];
    printf("Program 2 (dynamic loading)\n");
    printf("Commands:\n");
    printf("0 - switch library\n");
    printf("1 <number> - convert number\n");
    printf("2 <num1> <num2> ... <numN> - sort array\n");
    printf("Enter command: ");
    
    while (fgets(input, sizeof(input), stdin)) {
        if (input[0] == '0') {
            current_lib = (current_lib == 1) ? 2 : 1;
            if (current_lib == 1) {
                if (!load_library("./lib/libimpl1.so")) {
                    fprintf(stderr, "Failed to switch to libimpl1.so\n");
                }
            } else {
                if (!load_library("./lib/libimpl2.so")) {
                    fprintf(stderr, "Failed to switch to libimpl2.so\n");
                }
            }
        } else if (input[0] == '1') {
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
    
    if (handle) dlclose(handle);
    return 0;
}