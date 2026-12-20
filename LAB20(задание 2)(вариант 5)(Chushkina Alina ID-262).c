#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

#define FNAME_IN "inputdata.dat"
#define FNAME_OUT "inputdata_var5.dat"

int transform_file_var5(const char* src_name, const char* dst_name);

int main(void)
{
	SetConsoleOutputCP(65001);
	SetConsoleCP(65001);

	printf("Преобразование файла %s по Варианту 5 (x = x - 1000)...\n", FNAME_IN);
	if (!transform_file_var5(FNAME_IN, FNAME_OUT))
	{
		puts("Ошибка при обработке файла.");
		return 1;
	}

	printf("Успешно! Преобразованные данные записаны в файл %s\n", FNAME_OUT);
	return 0;
}

int transform_file_var5(const char* src_name, const char* dst_name)
{
	FILE* in = fopen(src_name, "rt");
	if (in == NULL)
	{
		printf("Ошибка: не удалось открыть %s для чтения.\n", src_name);
		return 0;
	}

	FILE* out = fopen(dst_name, "wt");
	if (out == NULL)
	{
		printf("Ошибка: не удалось создать %s для записи.\n", dst_name);
		fclose(in);
		return 0;
	}

	double val = 0.0;
	int count = 0;

	while (fscanf(in, "%lf", &val) == 1)
	{
		double transformed = val - 1000.0;
		fprintf(out, "%.4f\n", transformed);
		count++;
	}

	fclose(in);
	fclose(out);

	if (count == 0)
	{
		puts("Предупреждение: исходный файл не содержал чисел.");
	}
	else
	{
		printf("Успешно обработано чисел: %d\n", count);
	}

	return 1;
}
