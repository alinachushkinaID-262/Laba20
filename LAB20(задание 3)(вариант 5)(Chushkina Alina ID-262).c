#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <windows.h>

#define MAX_LINE_LEN 256
#define FNAME_TEXT "winter.txt"

void process_text_file(const char* fname);

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);

	printf("Анализ текстового файла %s с помощью fgets():\n", FNAME_TEXT);
	process_text_file(FNAME_TEXT);

	return 0;
}

void process_text_file(const char* fname)
{
	FILE* in = fopen(fname, "rt");
	if (in == NULL)
	{
		printf("Ошибка: не удалось открыть файл %s. Создайте его в папке проекта.\n", fname);
		return;
	}

	char buffer[MAX_LINE_LEN];
	int line_num = 1;

	while (fgets(buffer, sizeof(buffer), in) != NULL)
	{
		// Удаляем символ переноса строки в конце (поддержка Windows \r\n и Linux \n)
		buffer[strcspn(buffer, "\r\n")] = '\0';

		printf("Строка %2d (длина: %3d символов): %s\n",
			line_num, (int)strlen(buffer), buffer);
		line_num++;
	}

	if (fclose(in) != 0)
	{
		puts("Ошибка закрытия файла.");
	}
}