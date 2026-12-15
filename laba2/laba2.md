# Отчет по лабораторной работе №2
## Тема: Структуры 
# Задача 1. Создать структуру с указателем на функцию
**Постановка задачи:** создать структуру, одно из полей которой является указателем на функцию. Вызовите эту функцию через имя переменной структуры и поле указателя на функцию.

**Математическая модель:** структура Operation содержит поле name (название операции) и поле func — указатель на функцию с сигнатурой double (*)(double, double). В поле func записывается адрес функции add, после чего функция вызывается через переменную структуры: op.func(a, b). Это то же самое, что (*op.func)(a, b).

**Список идентификаторов:**
| Имя переменной | Тип данных | Смысловое обозначение |
| :--- | :--- | :--- |
| op | struct Operation | переменная структуры с названием операции и указателем на функцию |
| name | const char * | название операции (поле структуры) |
| func | double (*)(double, double) | указатель на функцию с двумя параметрами double (поле структуры) |
| a, b | double | операнды, вводятся с клавиатуры |
| x, y | double | параметры функции add |

**Код программы**
```c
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
```
**Результат выполненной работы:**

![alt text](task1.png)

# Задача 2. Структура для вектора в трёхмерном пространстве
**Постановка задачи:** реализовать структуру для вектора в 3D пространстве и добавьте следующие функции:
•	Скалярное умножение векторов;
•	Векторное произведение;
•	Модуль вектора;
•	Распечатка вектора.
В структуре также должно быть поле для хранения имени вектора.

**Математическая модель:** 
Пусть a = (x₁, y₁, z₁), b = (x₂, y₂, z₂). 
Тогда:
Скалярное произведение: a • b = x₁x₂ + y₁y₂ + z₁z₂
Векторное произведение: a × b = (y₁z₂ − z₁y₂, z₁x₂ − x₁z₂, x₁y₂ − y₁x₂)
Модуль вектора: |a| = √(x₁² + y₁² + z₁²)

**Список идентификаторов**
| Имя переменной | Тип данных | Смысловое обозначение |
| :--- | :--- | :--- |
| a, b, c | struct Vector3D | два введённых вектора и результат векторного произведения |
| name | char[32] в структуре, const char * в cross | имя вектора |
| x, y, z | double | координаты вектора (поля структуры) |
| v | struct Vector3D | параметр функций length и print_vector |
| r | struct Vector3D | результат внутри функции cross |

**Код программы**
```c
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

```
**Результат выполненной работы:**

![alt text](task2.png)

# Задача 3. Вычисление комплексной экспоненты
**Постановка задачи:** Используя структуру для представления комплексного числа, вычислить комплексную экспоненту eᶻ для числа z ∈ ℂ.
Формула экспоненты:
exp(z) = 1 + z + z²/2! + z³/3! + ⋯ + zⁿ/n!

**Математическая модель:** Экспонента вычисляется как частичная сумма ряда:
exp(z) ≈ Σ zᵏ / k!, k = 0, 1, …, n
Член ряда с номером k строится по шагам: zᵏ = zᵏ⁻¹ × z (степень через умножение) и k! = (k − 1)! × k. Деление zᵏ на k! — это умножение на скаляр λ = 1 / k!. Используются операции из постановки: сложение, умножение, умножение на скаляр и модуль.
Для проверки результата служит формула Эйлера: при z = a + bi выполняется exp(z) = eᵃ (cos b + i sin b).

**Список идентификаторов**
| Имя переменной | Тип данных | Смысловое обозначение |
| :--- | :--- | :--- |
| z, result | struct Complex | аргумент и результат вычисления экспоненты |
| re, im | double | действительная и мнимая части (поля структуры) |
| n | int | число членов ряда |
| z1, z2 | struct Complex | операнды функций complex_add и complex_mul |
| lambda | double | вещественный множитель в complex_scale |
| sum | struct Complex | накапливаемая сумма ряда |
| power | struct Complex | текущая степень z в степени k |
| fact | double | текущий факториал k! |
| k | int | номер члена ряда (счётчик цикла) |
| r | struct Complex | результат внутри вспомогательных функций |

**Код программы**
```c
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

```
**Результат выполненной работы**

![alt text](task3.1.png)

![alt text](task3.2.png)
# Задача 4. Структура с битовыми полями для даты
**Постановка задачи:** Используя битовые поля в структуре C, создайте структуру для хранения даты (например, даты рождения).
Ссылки для справки:
•	cppreference
•	Wikipedia

**Математическая модель:**Дата хранится в трёх битовых полях. День (1–31) занимает 5 бит (2⁵ = 32 значения), месяц (1–12) — 4 бита (2⁴ = 16 значений), год (0–2047) — 11 бит (2¹¹ = 2048 значений). Всего 20 бит, поэтому структура помещается в одно машинное слово: sizeof равен 4 байтам, а три обычные переменные int заняли бы 12 байт.

**Список идентификаторов:**
| Имя переменной | Тип данных | Смысловое обозначение |
| :--- | :--- | :--- |
| birth | struct Date | переменная структуры с датой рождения |
| day | unsigned int : 5 | день (поле структуры) |
| month | unsigned int : 4 | месяц (поле структуры) |
| year | unsigned int : 11 | год (поле структуры) |
| d, m, y | int | введённые значения дня, месяца и года (для проверки диапазона) |

**Код программы**
```c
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

```
**Результат выполненной работы:** 

![alt text](task4.png)
# Задача 5. Реализация двусвязного списка
**Постановка задачи:** Реализовать структуру и функции для создания и наполнения двусвязного списка, а также функции для его обхода и распечатки:
•	Прямой обход списка с выводом значений;
•	Обратный обход списка с выводом значений.

**Математическая модель:** Список состоит из узлов struct Node. В каждом узле хранится значение double value и два указателя: на предыдущий (prev) и следующий (next) узлы. Структура struct List хранит указатели на первый (head) и последний (tail) узлы. Новый узел добавляется в конец списка: его prev указывает на бывший последний узел, а next равен NULL.
•	Прямой обход: от head по полю next до NULL.
•	Обратный обход: от tail по полю prev до NULL.
•	Освобождение памяти: free для каждого узла, начиная с head.

**Список идентификаторов:**
| Имя переменной | Тип данных | Смысловое обозначение |
| :--- | :--- | :--- |
| value | double | значение в узле (поле структуры) и параметр list_push_back |
| prev, next | struct Node * | поля узла: указатели на предыдущий и следующий узлы |
| head, tail | struct Node * | поля списка: первый и последний узлы |
| list | struct List в main, struct List * в функциях | двусвязный список / указатель на него |
| node, cur, next | struct Node * | вспомогательные указатели на узлы |
| n | int | количество элементов списка |
| i | int | счётчик цикла |
| x | double | вводимое с клавиатуры значение |

**Код программы:**
```c
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
struct Node 
{
    double value;         
    struct Node *prev;    
    struct Node *next;    
};
struct List 
{
    struct Node *head;    
    struct Node *tail;    
};
void list_init(struct List *list) 
{
    list->head = NULL;
    list->tail = NULL;
}
int list_push_back(struct List *list, double value) {
    struct Node *node = (struct Node *)malloc(sizeof(struct Node));
    if (node == NULL) return 0;
    node->value = value;
    node->next = NULL;
    node->prev = list->tail;
    if (list->tail != NULL)
        list->tail->next = node;
    else
        list->head = node;
    list->tail = node;
    return 1;
}
void list_print_forward(const struct List *list) 
{
    const struct Node *cur;
    for (cur = list->head; cur != NULL; cur = cur->next)
        printf("%.2f ", cur->value);
    printf("\n");
}
void list_print_backward(const struct List *list) 
{
    const struct Node *cur;
    for (cur = list->tail; cur != NULL; cur = cur->prev)
        printf("%.2f ", cur->value);
    printf("\n");
}
void list_free(struct List *list) 
{
    struct Node *cur = list->head;
    struct Node *next;
    while (cur != NULL) 
    {
        next = cur->next;
        free(cur);
        cur = next;
    }
    list->head = NULL;
    list->tail = NULL;
}

int main(void) 
{
    struct List list;
    int n, i;
    double x;
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    list_init(&list);
    printf("Введите количество элементов списка: ");
    scanf("%d", &n);
    if (n <= 0) 
    {
        printf("Некорректное количество элементов.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("Элемент %d: ", i + 1);
        scanf("%lf", &x);
        list_push_back(&list, x);
    }
    printf("Прямой обход:   ");
    list_print_forward(&list);
    printf("Обратный обход: ");
    list_print_backward(&list);
    list_free(&list);
    return 0;
}
```
**Результат выполненной работы:**

![alt text](task5.png)

# Информация о студенте 

Сергиевич Алёна Романовна

1 курс

Группа ПОО/26