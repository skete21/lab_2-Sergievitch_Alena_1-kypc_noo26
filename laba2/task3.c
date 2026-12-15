#include <stdio.h>
#include <math.h>
#include <windows.h>
struct Complex 
{
    double re, im;
};
struct Complex complex_add(struct Complex z1, struct Complex z2) 
{
    struct Complex r = { z1.re + z2.re, z1.im + z2.im };
    return r;
}
struct Complex complex_mul(struct Complex z1, struct Complex z2) 
{
    struct Complex r = {
        z1.re * z2.re - z1.im * z2.im,
        z1.re * z2.im + z2.re * z1.im
    };
    return r;
}
struct Complex complex_scale(struct Complex z, double lambda) {
    struct Complex r = { lambda * z.re, lambda * z.im };
    return r;
}
double complex_abs(struct Complex z) {
    return sqrt(z.re * z.re + z.im * z.im);
}
struct Complex complex_exp(struct Complex z, int n) {
    struct Complex sum = {1.0, 0.0}, power = {1.0, 0.0};
    double fact = 1.0;
    int k;
    for (k = 1; k <= n; k++) {
        power = complex_mul(power, z);
        fact *= k;
        sum = complex_add(sum, complex_scale(power, 1.0 / fact));
    }
    return sum;
}
int main(void) 
{
    struct Complex z, result;
    int n;
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    printf("Введите действительную и мнимую части z: ");
    scanf("%lf %lf", &z.re, &z.im);
    printf("Введите число членов ряда n: ");
    scanf("%d", &n);
    result = complex_exp(z, n);
    printf("exp(z) = %.6f + %.6fi\n", result.re, result.im);
    printf("|exp(z)| = %.6f\n", complex_abs(result));
    printf("Проверка: exp(a)*cos(b) = %.6f, exp(a)*sin(b) = %.6f\n",
           exp(z.re) * cos(z.im), exp(z.re) * sin(z.im));
    return 0;
}