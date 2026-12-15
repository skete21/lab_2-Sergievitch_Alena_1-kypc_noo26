#include <stdio.h>
#include <math.h>
#include <windows.h>
struct Vector3D
{
    char name[32];
    double x, y, z;
};
double dot(struct Vector3D a, struct Vector3D b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
struct Vector3D cross(struct Vector3D a, struct Vector3D b, const char *name)
{
    struct Vector3D r;
    snprintf(r.name, 32, "%s", name);
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    return r;
}
double length(struct Vector3D v)
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}
void print_vector(struct Vector3D v)
{
    printf("%s = (%.2f, %.2f, %.2f)\n", v.name, v.x, v.y, v.z);
}
int main(void)
{
    struct Vector3D a, b, c;
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    snprintf(a.name, 32, "a");
    snprintf(b.name, 32, "b");
    printf("Введите координаты вектора a (x y z): ");
    scanf("%lf %lf %lf", &a.x, &a.y, &a.z);
    printf("Введите координаты вектора b (x y z): ");
    scanf("%lf %lf %lf", &b.x, &b.y, &b.z);
    print_vector(a);
    print_vector(b);
    printf("Скалярное произведение: %.2f\n", dot(a, b));
    c = cross(a, b, "a x b");
    print_vector(c);
    printf("Модуль вектора %s: %.4f\n", a.name, length(a));
    printf("Модуль вектора %s: %.4f\n", b.name, length(b));
    return 0;
}