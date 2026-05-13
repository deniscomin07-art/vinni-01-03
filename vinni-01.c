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



#include <stdio.h>
#include <locale.h>
#define AR_LEN 100

struct Call {
	int h;
	int m;
	char city[50];
	int tariff;
	int duration;
};

int main(void) {
	setlocale(LC_ALL, "");
	
	struct Call ar[AR_LEN];
	FILE *f_in = fopen("C:/Users/Denis/Documents/C++/in.txt", "r");
	struct Call call;
	int count = 0;
	
	while (count < AR_LEN && 
		   4 == fscanf(f_in, "%d:%d %s %d %d", 
					   &call.h, &call.m, call.city, 
					   &call.tariff, &call.duration)) {
		ar[count] = call;
		++count;
	}
	
	fclose(f_in);
	
	int i;
	for (i = 0; i < count; ++i) {
		printf("%02d:%02d %s %d %d\n", 
			   ar[i].h, ar[i].m, ar[i].city, 
			   ar[i].tariff, ar[i].duration);
	}
	
	return 0;
}
