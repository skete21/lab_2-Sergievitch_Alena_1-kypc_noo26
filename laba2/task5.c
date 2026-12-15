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