#include <stdio.h>
#include <windows.h>
struct Operation
{
    const char *name;                   
    double (*func)(double, double);      
};

double add(double x, double y)
{
    return x + y;
}
int main(void)
{
    struct Operation op;
    double a, b;
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    op.name = "сложение";
    op.func = add;
    printf("Введите два числа: ");
    scanf("%lf %lf", &a, &b);

    printf("Операция: %s\n", op.name);
    printf("Результат: %.2f\n", op.func(a, b));
    return 0;
}