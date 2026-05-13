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
/** Для КТ-2 302 */
/** Этап 1 из 5. Чтение из файла в массив и эхо-печать */
// 15:30 - 17:00 (1 час 30 минут)
/** Этап 2 из 5. Частичное выполнение задания. Без сортировки */
// 13:33 - 13:58 (0 часов 25 минут) Итого: 0 часов 39 минут 

#include <stdio.h>
#include <string.h>
#include <locale.h>

#define AR_LEN 100

// Город и накопленная стоимость
struct Route {
	char station[50];
	int cost;
};

int main(void) {
	setlocale(LC_ALL, "");
	
	struct Route ar[AR_LEN];
	int count = 0;
	int i;
	
	FILE *f_in = fopen("in.txt", "r");
	if (!f_in) {
		printf("Ошибка открытия файла\n");
		return 1;
	}
	
	char time[10];   
	char station[50];
	int tariff;
	int duration;
	
	// Чтение строк из файла
	while (
		   count < AR_LEN &&
		   fscanf(f_in, "%s %s %d %d", time, station, &tariff, &duration) == 4
		   ) {
		int station_idx = -1;
		
		// ищем город в массиве
		for (i = 0; i < count; ++i) {
			if (strcmp(station, ar[i].station) == 0) {
				station_idx = i;
				break;
			}
		}
		
		int cost = tariff * duration; // стоимость разговора
		
		if (station_idx == -1) {
			// новый город
			strcpy(ar[count].station, station);
			ar[count].cost = cost;
			count++;
		} else {
			// добавляем к существующему
			ar[station_idx].cost += cost;
		}
	}
	
	fclose(f_in);
	
	// вывод на экран 
	for (i = 0; i < count; ++i) {
		printf("%s %d\n", ar[i].station, ar[i].cost);
	}
	
	return 0;
}
