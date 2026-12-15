#include <stdio.h>
#include <windows.h>
struct Date 
{
    unsigned int day   : 5;   
    unsigned int month : 4;   
    unsigned int year  : 11;  
};
int main(void) 
{
    struct Date birth;
    int d, m, y;
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    printf("Введите дату рождения (день месяц год): ");
    scanf("%d %d %d", &d, &m, &y);
    if (d < 1 || d > 31 || m < 1 || m > 12 || y < 0 || y > 2047) 
    {
        printf("Некорректная дата.\n");
        return 1;
    }
    birth.day = d;
    birth.month = m;
    birth.year = y;
    printf("Дата рождения: %02d.%02d.%04d\n", (int)birth.day, (int)birth.month, (int)birth.year);
    printf("Размер структуры Date: %zu байт\n", sizeof(struct Date));
    return 0;
}