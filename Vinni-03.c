/*
15.	В базе хранятся сведения о работе междугородной телефонной станции
Структура входного файла in.txt (Начало разговора Город Тариф Время)
18:15	Москва	5	5
18:30	СПб	20	7
18:45	Москва	5	15
...
Определить стоимость разговоров по каждому городу, упорядочив список по городу.
Структура выходного файла out.txt
Город	Стоимость
Москва	100
СПб	140
*/
/** Задание Гусятинер Л.Б., КМПО, 2022 */
/** Решение Коминцев Д.В., КМПО,  */
/** Для КТ-2 301 / 302 / 305 / 306 / 309 / 315 ИС-23 */
/** Этап 1 из 5. Чтение из файла в массив и эхо-печать */
// 12:57 - 13:11 (0 часов 14 минут)
/** Этап 2 из 5. Частичное выполнение задания. Без сортировки */
// 13:33 - 13:58 (0 часов 25 минут) Итого: 0 часов 39 минут 
/** Этап 3 из 5. Функции. Сортировка. */
// 8:40 - 8:58 (0 часов 18 минут) Итого: 0 часов 57 минут

#include <stdio.h>
#include <string.h>
#include <locale.h>

#define AR_LEN 100

// структура: город и общая стоимость разговоров
struct Route {
	char station[50];
	int cost;
};

// сравнение городов по алфавиту
int lt(struct Route a, struct Route b);

// обмен элементов
void swap(struct Route *pa, struct Route *pb);

// сортировка выбором
void ar_sort(struct Route ar[], int n);

// вывод массива в файл
void ar_print(FILE *f, struct Route ar[], int n);

int main(void) {
	setlocale(LC_ALL, "");
	
	struct Route ar[AR_LEN];
	int count = 0;
	
	FILE *f_in = fopen("in.txt", "r");
	if (!f_in) {
		printf("Ошибка открытия файла in.txt\n");
		return 1;
	}
	
	char time[10];
	char station[50];
	int tariff, duration;
	
	// чтение данных из файла
	while (
		   count < AR_LEN &&
		   fscanf(f_in, "%s %s %d %d",
				  time, station, &tariff, &duration) == 4
				  ) {
		int idx = -1;
		
		// поиск города в массиве
		for (int i = 0; i < count; ++i) {
			if (strcmp(ar[i].station, station) == 0) {
				idx = i;
				break;
			}
		}
		
		// стоимость текущего разговора
		int cost = tariff * duration;
		
		if (idx == -1) {
			// новый город
			strcpy(ar[count].station, station);
			ar[count].cost = cost;
			count++;
		} else {
			// добавление стоимости
			ar[idx].cost += cost;
		}
	}
	
	fclose(f_in);
	
	// сортировка массива
	ar_sort(ar, count);
	
	FILE *f_out = fopen("out.txt", "w");
	if (!f_out) {
		printf("Ошибка открытия файла out.txt\n");
		return 1;
	}
	
	// вывод результата
	fprintf(f_out, "Город Стоимость\n");
	ar_print(f_out, ar, count);
	
	fclose(f_out);
	
	return 0;
}

// сравнение двух городов
int lt(struct Route a, struct Route b) {
	return strcmp(a.station, b.station) < 0;
}

// обмен двух элементов массива
void swap(struct Route *pa, struct Route *pb) {
	struct Route tmp = *pa;
	*pa = *pb;
	*pb = tmp;
}

// сортировка выбором по названию города
void ar_sort(struct Route ar[], int n) {
	for (int i = 0; i < n - 1; ++i) {
		int imin = i;
		
		for (int j = i + 1; j < n; ++j) {
			if (lt(ar[j], ar[imin])) {
				imin = j;
			}
		}
		
		if (i != imin) {
			swap(&ar[i], &ar[imin]);
		}
	}
}

// вывод массива в файл
void ar_print(FILE *f, struct Route ar[], int n) {
	for (int i = 0; i < n; ++i) {
		fprintf(f, "%s %d\n",
				ar[i].station,
				ar[i].cost);
	}
}
