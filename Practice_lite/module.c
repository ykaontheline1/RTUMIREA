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
		FILE *f = fopen(argv[1], "r");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			fclose(f);
			return;	
		}

		// проверка искомого значения
		if (strlen(argv[3]) == 0)
		{
			perror("Искомое значение не может быть пустым\n");
			fclose(f);
			return;
		}

		// создание временного файла
		FILE *tmp = fopen("temp.txt", "w");
		if (tmp == false)
		{
			perror("Ошибка создание временного файла\n");
			fclose(f);
			fclose(tmp);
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
		if ((remove(argv[1]) != 0) || (rename("temp.txt", argv[1]) != 0))
		{
			fclose(f);
			fclose(tmp);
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
		// проверка на количество аргументов для этой функции с этим флагом
		if (argc != 4)
		{
			printf("Неправильный ввод аргументов\n");
			return;
		}

		// открытие и проверка на правильность открытия файла
		FILE *f = fopen(argv[1], "r");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			fclose(f);
			return;
		}

		// создание временного файла
    		FILE *tmp = fopen("temp.txt", "w");
    		if (tmp == false)
		{
        		perror("Ошибка создания временного файла\n");
        		fclose(tmp);
			fclose(f);
        		return;
    		}
		
		// буфер под одну строку
   		char buffer[4096];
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
    		if ((remove(argv[1]) != 0) || (rename("temp.txt", argv[1]) != 0))
		{
        		perror("Ошибка замены файла\n");
			fclose(tmp);
			fclose(f);
        		return;
    		}

		fclose(tmp);
		fclose(f);	

	}
}

//------------------------------------------------------------------------------------------------------------------

// работа с флагом -p (добавление текста в начало каждой строки)
void beginning_f(int argc, char *argv[])
{
	// проверка флага -p
	if (strcmp(argv[2], "-p") == 0)
	{

		// проверка на количество аргументов для этой функции с этим флагом
		if (argc != 4)
		{
			printf("Неправильный ввод аргументов\n");
			return;
		}

		// открытие и проверка на правильность открытия файла
		FILE *f = fopen(argv[1], "rb");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			fclose(f);
			return;
		}
		
		// создание временного файла
    		FILE *tmp = fopen("temp.txt", "w");
    		if (tmp == false)
		{
        		perror("Ошибка создания временного файла\n");
			fclose(f);
        		fclose(tmp);
        		return;
    		}

		char buffer[4096];
		
		// чтение файла построчно
        	while (fgets(buffer, sizeof(buffer), f) != false)
        	{
            		// запись указанного значения во временный файл
            		fputs(argv[3], tmp);

            		// запись прочитанной строки из исходногр файла
            		fputs(buffer, tmp);
        	}

		// замена старого файла на новый
    		if ((remove(argv[1]) != 0) || (rename("temp.txt", argv[1]) != 0))
		{
        		perror("Ошибка замены файла\n");
			fclose(tmp);
			fclose(f);
        		return;
    		}

		fclose(tmp);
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
		FILE *f = fopen(argv[1], "r");
		if (f == false)
		{
			perror("Ошибка открытия файла\n");
			fclose(f);
			return;
		}

		// создание временного файла
    		FILE *tmp = fopen("temp.txt", "w");
    		if (tmp == false)
		{
        		perror("Ошибка создания временного файла\n");
			fclose(f);
        		fclose(tmp);
        		return;
    		}

		char buffer[4096];

		// чтение исходного файла построчно
        	while (fgets(buffer, sizeof(buffer), f) != false)
        	{
            		// длина прочитанной строки
           		size_t len = strlen(buffer);

            		// если строка обычная (не последняя)
            		if (len > 0 && buffer[len - 1] == '\n')
            		{
 				// замена \n на конец строки \0
                		buffer[len - 1] = '\0';

                		// запись: строка из файла + указанное значение + \n
                		fprintf(tmp, "%s%s\n", buffer, argv[3]);
           		}
            		else
            		{
                		// это последняя строчка; запись: строка из файла + указанное значение
                		fprintf(tmp, "%s%s", buffer, argv[3]);
            		}
		}

		// замена старого файла на новый
    		if ((remove(argv[1]) != 0) || (rename("temp.txt", argv[1]) != 0))
		{
        		perror("Ошибка замены файла\n");
			fclose(f);
			fclose(tmp);
        		return;
    		}

		fclose(tmp);
		fclose(f);

	}	
}
