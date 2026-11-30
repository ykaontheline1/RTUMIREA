#include <stdio.h>
#include <stdlib.h>
#include "module.h"
#include <stdbool.h>

int main(int argc, char* argv[])
{
    // Флаги для проверки правильности ввода
    bool provkey = true;
    bool prov_arf = true;

    // Проверка на достаточное количество аргументов (должны же быть: минимум 1 выражение + флаг + ключ)
    if (argc < 6 || (argc - 3) % 3 != 0)
    {
        printf("Неправильно!\n");
        return 1;
    }
    
    int expr_count = (argc - 3) / 3;

    // Создание динамического массива для хранения ответов
    int *arr = (int *)malloc(expr_count * sizeof(int));    
    if (arr == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }
    
    // Значение ключа и указатель для проверки ошибок
    long int key = 0;
    char *errkey;

    // Проверка флага -k и значения ключа
    if (argv[argc-2][0] == '-' && argv[argc-2][1] == 'k' && argv[argc-2][2] == '\0')
    {
        if (*argv[argc-1] == '\0')
        {
            printf("Нет значения ключа.\n");
            provkey = false;
        }
        else
        {
            key = strtol(argv[argc-1], &errkey, 10);
            if (*errkey != '\0')
            {
                printf("Неправильное значение ключа.\n");
                provkey = false;
            }
        }
    }
    else
    {
        printf("Неправильный флаг.\n");
        provkey = false;
    }    

    // Перебор пар аргументов для вычислений
    for(int i = 2; i < argc - 2; i += 3)
    {    
        char *err1, *err2;
        
        // Чтение операндов
        long int num1 = strtol(argv[i-1], &err1, 10);
        long int num2 = strtol(argv[i+1], &err2, 10);

        if (*err1 != '\0')
        {
            printf("Неправильный ввод левого операнда.\n");
            prov_arf = false;
        }
        else if (*err2 != '\0')
        {
            printf("Неправильный ввод правого операнда.\n");
            prov_arf = false;
        }    

        // Вызов функции вычисления и сохранение результата
        int res = arf(&num1, &num2, &argv[i][0], &prov_arf);    
        arr[i/3] = res;    
    }
    
    // Если есть ошибки, то завершение работы
    if (!provkey || !prov_arf)
    {
        free(arr);
        return 1;
    }

    // Вывод всех ответов
    for(int i = 0; i < expr_count; i++)
    {
        printf("Ответ №%d: %d\n", i + 1, arr[i]);
    }

    // Вывод расшифрованной строки
    res_str(&argc, &key, arr);
        
    // Освобождение памяти
    free(arr);
    
    return 0;
}
