#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

#define FNAME_NUM "number.txt"

double calc_average_from_file(const char* fname);

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);

	double avg = calc_average_from_file(FNAME_NUM);
	printf("Среднее арифметическое чисел из %s = %.4f\n", FNAME_NUM, avg);

	return 0;
}

double calc_average_from_file(const char* fname)
{
	FILE* in = fopen(fname, "rt");
	if (in == NULL)
	{
		printf("Ошибка: не удалось открыть файл %s для чтения.\n", fname);
		return 0.0;
	}

	int val = 0;
	long long sum = 0;
	int count = 0;

	while (fscanf(in, "%d", &val) == 1)
	{
		sum += val;
		count++;
	}

	if (fclose(in) != 0)
	{
		puts("Ошибка закрытия файла.");
	}

	if (count == 0)
	{
		puts("Файл пуст или не содержит чисел.");
		return 0.0;
	}

	return (double)sum / count;
}
