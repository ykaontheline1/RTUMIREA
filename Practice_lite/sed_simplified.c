#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "module.h"

int main(int argc, char *argv[])
{
	// проверка на правильность написания формата (txt)
	int len = strlen(argv[1]);
	if (len < 4 || strcmp(argv[1] + len - 4, ".txt") != 0)
	{
		perror("Неправильный формат файла\n");
		return 1;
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
	FILE *f = fopen(argv[1], "r");
	if (f == false)
	{
		perror("Ошибка открытия файла\n");
		return 1;
	}

	// вывод текста файла после выполнения команды (чтобы был виден результат)
	// int ch;
	//while ((ch = fgetc(f)) != EOF)
	//{
	//	fputc(ch, stdout);
	//}

	return 0;
}
