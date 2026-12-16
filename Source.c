#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

#define MAX_SIZE 100

int* secondMax(int* a, int n);

int main(void) {
	int a[MAX_SIZE];
	int n;
	int i;
	int* sec_max;

	setlocale(LC_CTYPE, "RUS");

	printf("Программа поиска второго по величине элемента массива\n\n");

	printf("Введите количество элементов массива (от 1 до %d): ", MAX_SIZE);
	if (scanf("%d", &n) != 1 || n < 1 || n > MAX_SIZE) {
		printf("Ошибка: некорректный размер массива.\n");
		return 1;
	}

	for (i = 0; i < n; i++) {
		printf("a[%d] = ", i);
		if (scanf("%d", &a[i]) != 1) {
			printf("Ошибка ввода элемента массива.\n");
			return 1;
		}
	}

	printf("\nВведенный массив:\n");
	for (i = 0; i < n; i++) {
		printf("%d ", a[i]);
	}
	printf("\n\n");

	sec_max = secondMax(a, n);

	if (sec_max != NULL) {
		printf("Второй по величине элемент: %d\n", *sec_max);
		printf("Индекс элемента: %td\n", sec_max - a);
	}
	else {
		printf("Второй по величине элемент отсутствует (возвращен NULL).\n");
	}

	return 0;
}

int* secondMax(int* a, int n) {
	int* max_ptr;
	int* second_ptr;
	int* end;
	int* p;

	if (a == NULL || n <= 1) {
		return NULL;
	}

	max_ptr = a;
	second_ptr = NULL;
	end = a + n;

	for (p = a + 1; p < end; p++) {
		if (*p > *max_ptr) {
			second_ptr = max_ptr;
			max_ptr = p;
		}
		else if (*p < *max_ptr) {
			if (second_ptr == NULL || *p > *second_ptr) {
				second_ptr = p;
			}
		}
	}

	return second_ptr;
}