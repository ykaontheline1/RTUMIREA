#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "module.h"

int main(int argc, char *argv[])
{
	// проверка на правильность написания названия файла
	char right_name[] = "input.txt";
	for (int i = 0; i < (sizeof(right_name) / sizeof(right_name[0])); i++)
	{
		if (right_name[i] != argv[1][i])
		{
			printf("Неправильно написано название файла\n");
			return 1;
		}
	}

	// вызов одной из функций
	replace_f(argc, argv);
	delete_string_f(argc, argv);
	beginning_f(argc, argv);
	end_f(argc, argv);
	
	// проверка на наличие флага
	if ((strcmp(argv[2], "-r") != 0) && (strcmp(argv[2], "-d") != 0) && (strcmp(argv[2], "-p") != 0) && (strcmp(argv[2], "-s") != 0))
	{
		printf("Такого флага нет\n");
	}

	// проверка открытия файла
	FILE *f = fopen("input.txt", "r");
	if (f == false)
	{
		perror("Ошибка открытия файла\n");
		return 1;
	}
	int ch;

	// вывод текста файла после выполнения команды (чтобы был виден результат)
	while ((ch = fgetc(f)) != EOF)
	{
		fputc(ch, stdout);
	}

	return 0;
}
