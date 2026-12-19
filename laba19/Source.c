#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>

#define N 100

typedef struct 
{
    char surname[50], position[50];
    int d, m, y, term;
    double salary;
} Worker;

void task1();
void task2();
int  toJDN(int d, int m, int y);

int main()
{
    setlocale(LC_ALL, "RUS");
    task1();
    task2();
    return 0;
}

void task1()
{
    FILE* f = fopen("number.txt", "w");
    if (!f) return;
    fprintf(f, "5");
    fclose(f);

    int c;
    printf("\n=== Задание 1 ===\nДозаписать 12.56? (1/0) > ");
    scanf("%d", &c);
    if (c == 1) 
    {
        f = fopen("number.txt", "a"); 
        fprintf(f, "\n12.56\n");       
        fclose(f);
    }

    f = fopen("number.txt", "r");
    char buf[256];
    while (fgets(buf, sizeof(buf), f)) printf("%s", buf);
    fclose(f);
}

int toJDN(int d, int m, int y)
{
    int a = (14 - m) / 12;
    y += 4800 - a;
    m += 12 * a - 3;
    return d + (153 * m + 2) / 5 + 365 * y + y / 4 - y / 100 + y / 400 - 32045;
}

void task2() 
{
    Worker w[N];
    int n, i;

    printf("\n=== Задание 2 ===\nСколько работников? > ");
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        printf("Фамилия Должность d m y срок оклад > ");
        scanf("%49s %49s %d %d %d %d %lf",
            w[i].surname, w[i].position,
            &w[i].d, &w[i].m, &w[i].y, &w[i].term, &w[i].salary);
    }

    FILE* f = fopen("workers.txt", "w");
    for (i = 0; i < n; i++)
        fprintf(f, "%s %s %d %d %d %d %.2f\n",
            w[i].surname, w[i].position,
            w[i].d, w[i].m, w[i].y, w[i].term, w[i].salary);
    fclose(f);

    time_t t = time(NULL);
    struct tm* now = localtime(&t);
    int today = toJDN(now->tm_mday, now->tm_mon + 1, now->tm_year + 1900);

    printf("\nКонтракт истекает через <= 5 дней:\n");
    for (i = 0; i < n; i++)
    {
        int end = toJDN(w[i].d, w[i].m, w[i].y) + w[i].term;
        int left = end - today;
        if (left >= 0 && left <= 5)
            printf("%s (%s), осталось %d дн., оклад %.2f\n",
                w[i].surname, w[i].position, left, w[i].salary);
    }
}