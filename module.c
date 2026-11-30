#include "module.h"
#include <stdio.h>
#include <stdlib.h>

// Функция для вычисления арифметического выражения
int arf(long int *num1, long int *num2, char *s, bool *pr)
{
    int res = 0;

    switch (*s)
    {
        case '+':
            res = *num1 + *num2;
            break;
        case '-':
            res = *num1 - *num2;
            break;
        case '*':
            res = *num1 * *num2;
            break;
        case '%':
            if (*num2 == 0)
            {
                printf("Ошибка: деление на ноль.\n");
                *pr = false;
            }
            else
            {
                res = *num1 % *num2;
            }
            break;
        default:
            printf("Неизвестный оператор.\n");
            *pr = false;
            break;
    }
    
    return res;
}

// Функция для формирования и вывода результирующей строки
void res_str(int *argc, long int *key, int *arr)
{
    printf("Результирующая строка: ");
    int count = (*argc - 3) / 3;
    
    for (int i = 0; i < count; i++)
    {
        // Вычитаем ключ и преобразуем в символ ASCII
        printf("%c", arr[i] - *key);
    }
    printf("\n");
}
