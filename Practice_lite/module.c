#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "module.h"

//------------------------------------------------------------------------------------------------------------------

// работа с флагом -r (Замена неперекрывающихся вхождений)
void replace_f(int argc, char *argv[])
{
	// проверка флага -r
	if (strcmp(argv[2], "-r") == 0)
	{
		// проверка на количество аргументов для этой функции с этим флагом
		if (argc != 5)
		{
			printf("Неправильный ввод аргументов\n");
			return;
		}

		// очередная проверка на правильность открытия файла и открытие файла
		FILE *f = fopen("input.txt", "r");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			return;	
		}

		// проверка искомого значения
		if (strlen(argv[3]) == 0)
		{
			perror("Искомое значение не может быть пустым\n");
			return;
		}

		// создание временного файла
		FILE *tmp = fopen("temp.txt", "w");
		if (tmp == false)
		{
			perror("Ошибка создание временного файла\n");
			return;
		}
		
		// буфер под строку
		char line[4096];
		size_t old_len = strlen(argv[3]);

		// чтение файла построчно
		while (fgets(line, sizeof(line), f) != false)
		{
			// указатель на текущую позицию в строке
			char *position = line; 
			char *match;
		
			// поиск подстрочки в текущей строке
			while ((match = strstr(position, argv[3])) != false)
			{
				// запись в временный файл, что было до найденного значения
				fwrite(position, 1, match - position, tmp);

				// запись нового значения
				fputs(argv[4], tmp);

 				// сдвиг позиции указателя за конец старого искомого значения
				position = match + old_len;
			}

		// запись остатка строки
		fputs(position, tmp);

		}

		fclose(f);
		fclose(tmp);

		// замена старого файла на новый
		if (remove("input.txt") != 0 || rename("temp.txt", "input.txt") != 0)
		{
			perror("Ошибка замены файла");
		}
	}
}

//------------------------------------------------------------------------------------------------------------------

// работа с флагом -d (удаление строки, если найден указанный текст в ней)
void delete_string_f(int argc, char *argv[])
{
	// проверка флага -d
	if (strcmp(argv[2], "-d") == 0)
	{
		// открытие и проверка на правильность открытия файла
		FILE *f = fopen("input.txt", "r");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			return;
		}

		// проверка на количество аргументов для этой функции с этим флагом
		if (argc != 4)
		{
			printf("Неправильный ввод аргументов\n");
			return;
		}
		// создание временного файла
    		FILE *tmp = fopen("temp.txt", "w");
    		if (tmp == false)
		{
        		perror("Ошибка создания временного файла\n");
        		fclose(f);
        		return;
    		}
		
		// буфер под одну строку
   		char buffer[2048];
    		int deleted_count = 0;

		// чтение файла построчно
    		while (fgets(buffer, sizeof(buffer), f) != false)
		{
        		// проверка на наличие указанной строчки
        		if (strstr(buffer, argv[3]) == false)
			{
            			fputs(buffer, tmp);
        		}
			else
			{
            			deleted_count++;
        		}
    		}

		// замена старого файла на новый
    		if (remove("input.txt") != 0 || rename("temp.txt", "input.txt") != 0)
		{
        		perror("Ошибка замены файла\n");
        		return;
    		}

		fclose(tmp);
		fclose(f);	
	}
}

//------------------------------------------------------------------------------------------------------------------

// работа с флагом -p (добавление текста в начало)
void beginning_f(int argc, char *argv[])
{
	// проверка флага -p
	if (strcmp(argv[2], "-p") == 0)

	{
		// открытие и проверка на правильность открытия файла
		FILE *f = fopen("input.txt", "rb");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			return;
		}

		// проверка на количество аргументов для этой функции с этим флагом
		if (argc != 4)
		{
			printf("Неправильный ввод аргументов\n");
			return;
		}
	
		// добавление текста в начало файла
		fseek(f, 0, SEEK_END);
		long size = ftell(f);
    		fseek(f, 0, SEEK_SET);

    		char *old = malloc(size);
    		fread(old, 1, size, f);
    		fclose(f);

    		f = fopen("input.txt", "wb");
    		fprintf(f, "%s", argv[3]);
    		fwrite(old, 1, size, f);
    		free(old);
		fclose(f);
	}
}

//------------------------------------------------------------------------------------------------------------------

// работа с флагом -s (добавление текста в конец)
void end_f(int argc, char *argv[])
{
	// проверка флага -s
	if (strcmp(argv[2], "-s") == 0)
	{

		// проверка на количество аргументов для этой функции с этим флагом
		if (argc != 4)
		{
			printf("Неправильный ввод аргументов\n");
			return;
		}

		// очередная проверка на правильность открытия файла
		FILE *f = fopen("input.txt", "r");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			return;	
		}
		fclose(f);

		// добавление записи в конец файла
		f = fopen("input.txt", "a");
		fprintf(f, "%s", argv[3]);
		fclose(f);
	}
}
