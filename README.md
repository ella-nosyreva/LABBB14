#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

double* full_elements(double* ptr_array, int size);
double* calc_elements(double* ptr_array, int size);
int put_elements(double* ptr_array, int size);
double* secondMax(double* a, int n);
int find_min_abs_index(double* a, int n);

int main(void) {
	system("chcp 1251 > nul");
	setlocale(LC_CTYPE, "RUS");

	double* ptr_array = NULL;
	double* new_array = NULL;
	int size = 0;

	printf("Введите размер массива: ");
	if (scanf("%d", &size) != 1 || size <= 0) {
		puts("error");
		return -1;
	}

	ptr_array = (double*)malloc((size_t)size * sizeof(double));
	if (ptr_array == NULL) {
		puts("error");
		return -1;
	}

	full_elements(ptr_array, size);

	puts("\nМассив до преобразования:");
	put_elements(ptr_array, size);

	new_array = calc_elements(ptr_array, size);
	if (new_array == NULL) {
		puts("error");
		free(ptr_array);
		return -1;
	}

	puts("\nМассив после преобразования:");
	put_elements(new_array, size);

	double* sec_max = secondMax(new_array, size);
	if (sec_max != NULL) {
		printf("\nВторой максимум: %.4lf (индекс %td)\n", *sec_max, sec_max - new_array);
	} else {
		puts("\nВторой максимум отсутствует (NULL).");
	}

	int min_idx = find_min_abs_index(new_array, size);
	double sum_after = 0.0;
	for (int i = min_idx + 1; i < size; i++) {
		sum_after += new_array[i];
	}
	printf("Минимальный по модулю: %.4lf (индекс %d), сумма после него: %.4lf\n", new_array[min_idx], min_idx, sum_after);

	free(new_array);
	free(ptr_array);

	return 0;
}

double* full_elements(double* ptr_array, int size) {
	for (int i = 0; i < size; i++) {
		double x = i * 0.2;
		ptr_array[i] = sin(x) + 0.5 * cos(x);
	}
	return ptr_array;
}

double* calc_elements(double* ptr_array, int size) {
	double* res = (double*)malloc((size_t)size * sizeof(double));
	if (res == NULL) {
		return NULL;
	}

	for (int i = 0; i < size; i++) {
		res[i] = fabs(ptr_array[i]) * 2.0;
	}
	return res;
}

int put_elements(double* ptr_array, int size) {
	for (int i = 0; i < size; i++) {
		printf("y[%d] = %.4lf\n", i, ptr_array[i]);
	}
	return 0;
}

double* secondMax(double* a, int n) {
	if (a == NULL || n <= 1) {
		return NULL;
	}

	double* max_ptr = a;
	double* second_ptr = NULL;
	double* end = a + n;

	for (double* p = a + 1; p < end; p++) {
		if (*p > *max_ptr) {
			second_ptr = max_ptr;
			max_ptr = p;
		} else if (*p < *max_ptr) {
			if (second_ptr == NULL || *p > *second_ptr) {
				second_ptr = p;
			}
		}
	}

	return second_ptr;
}

int find_min_abs_index(double* a, int n) {
	int min_index = 0;
	for (int i = 1; i < n; i++) {
		if (fabs(a[i]) < fabs(a[min_index])) {
			min_index = i;
		}
	}
	return min_index;
}


# Домашнее задание к работе 14

## Условие задачи (вариант 10)

Тема: «Работа с указателями».

Реализуйте функцию `int* secondMax(int *a, int n)`, возвращающую указатель на второй по величине элемент. Если в массиве нет второго максимума, верните `NULL`. Проверьте массив из одного элемента.

---

## 1. Алгоритм и блок-схема

### Алгоритм

1. Задать константу максимального размера массива `MAX_SIZE = 100`.
2. Настроить локализацию (`setlocale(LC_CTYPE, "RUS")`) и вывести приветствие.
3. Запросить у пользователя количество элементов массива `n` и проверить, что `1 <= n <= 100`.
4. В цикле от `0` до `n - 1` считать элементы массива `a[i]` с клавиатуры, затем вывести введенный массив на экран.
5. Вызвать функцию `secondMax(a, n)`:
   - проверить, что указатель `a` не равен `NULL`, а размер `n > 1` (в противном случае вернуть `NULL`);
   - записать в указатель на наибольший элемент адрес первого элемента (`max_ptr = a`), установить `second_ptr = NULL` и границу массива `end = a + n`;
   - пройти по остальным элементам с помощью указателя `p` от `a + 1` до `end - 1`:
     - если `*p > *max_ptr`, обновить `second_ptr = max_ptr` и `max_ptr = p`;
     - иначе, если `*p < *max_ptr` и (`second_ptr == NULL` или `*p > *second_ptr`), обновить `second_ptr = p`;
   - вернуть указатель `second_ptr`.
6. В функции `main` проверить полученный указатель `sec_max`: если он не равен `NULL`, вывести значение `*sec_max` и его индекс `sec_max - a`, иначе вывести сообщение об отсутствии второго максимума.

### Блок-схема

<img width="478" height="496" alt="Диаграмма без названия drawio (1)" src="https://github.com/user-attachments/assets/1ef8f454-f657-458d-b4df-4e9cc593811c" />


*Исходный код схемы для draw.io: [Shema.drawio](Shema.drawio)*

---

## 2. Реализация программы

Исходный код программы: [Source.c](Source.c)

Прототип функции:

```c
int* secondMax(int *a, int n);
```

Реализация функции:

```c
int* secondMax(int *a, int n) {
	int *max_ptr;
	int *second_ptr;
	int *end;
	int *p;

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
		} else if (*p < *max_ptr) {
			if (second_ptr == NULL || *p > *second_ptr) {
				second_ptr = p;
			}
		}
	}

	return second_ptr;
}
```

---

## 3. Результаты работы программы

Пример 1 — обычный массив с положительными и отрицательными числами:

<img width="377" height="178" alt="Снимок экрана 2026-12-16 154903" src="https://github.com/user-attachments/assets/14107bd4-11d8-4069-8941-6b2e18590759" />


Пример 2 — массив из одного элемента:

<img width="345" height="103" alt="Снимок экрана 2026-12-16 155027" src="https://github.com/user-attachments/assets/a4d8107e-ca8d-4cc3-9bc0-bf663ba4e3c0" />


Пример 3 — массив с повторяющимися максимумами:

<img width="363" height="167" alt="Снимок экрана 2026-12-16 155130" src="https://github.com/user-attachments/assets/9308bde2-e1c1-4ab0-a483-23d2656773db" />


Пример 4 — массив, где все элементы одинаковые (второго максимума нет):

<img width="348" height="146" alt="Снимок экрана 2026-12-16 155236" src="https://github.com/user-attachments/assets/9c29ee3a-248f-46b1-acc4-08ddc1ea0baf" />


---

## 4. Информация о разработчике

- **ФИО:** Носырева Элла Юрьевна
- **Группа:** бОТИ-261
