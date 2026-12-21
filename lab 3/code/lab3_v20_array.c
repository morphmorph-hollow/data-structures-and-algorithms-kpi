#include <stdio.h>

/* Лабораторна робота 3, варіант 20, програма 1: черга на основі масиву (кільцевого).
   Задача: Йосиф Флавій, вибуває кожна k-та особа, вивести порядок вибування. */

#define QUEUE_SIZE 100 /* розмір масиву черги */

/* ===== Реалізація черги: кільцевий масив ===== */
typedef struct {
    int data[QUEUE_SIZE];
    int head;  /* індекс першого елемента */
    int count; /* кількість елементів у черзі */
} Queue;

void init_queue(Queue *q)
{
    q->head = 0;
    q->count = 0;
}

int is_empty(const Queue *q)
{
    return q->count == 0;
}

int is_full(const Queue *q)
{
    return q->count == QUEUE_SIZE;
}

/* Додає елемент у кінець черги. Повертає 1 при успіху, 0 якщо черга заповнена. */
int enqueue(Queue *q, int value)
{
    int tail;

    if (is_full(q)) {
        return 0;
    }
    tail = (q->head + q->count) % QUEUE_SIZE; /* кільцева адресація */
    q->data[tail] = value;
    q->count++;
    return 1;
}

/* Забирає елемент з початку черги. Повертає 1 при успіху, 0 якщо черга порожня. */
int dequeue(Queue *q, int *value)
{
    if (is_empty(q)) {
        return 0;
    }
    *value = q->data[q->head];
    q->head = (q->head + 1) % QUEUE_SIZE;
    q->count--;
    return 1;
}

/* Дивиться на перший елемент, не видаляючи його. */
int peek_front(const Queue *q, int *value)
{
    if (is_empty(q)) {
        return 0;
    }
    *value = q->data[q->head];
    return 1;
}

void destroy_queue(Queue *q)
{
    init_queue(q); /* масив статичний, звільняти нічого */
}

/* ===== Прикладна логіка задачі (однакова в обох програмах) ===== */

/* Задача Йосифа Флавія: n осіб стоять по колу і пронумеровані від 1 до n.
   Лічба починається з першої особи, і кожна k-та особа вибуває.
   Черга імітує коло: k-1 осіб переходять з початку в кінець черги, k-та вибуває. */
void josephus(int n, int k)
{
    Queue q;
    int i, c, x, remaining;

    init_queue(&q);
    for (i = 1; i <= n; i++) {
        if (!enqueue(&q, i)) {
            printf("Помилка: недостатньо місця в черзі для %d осіб\n", n);
            destroy_queue(&q);
            return;
        }
    }

    printf("Порядок вибування:");
    for (remaining = n; remaining > 1; remaining--) {
        for (c = 1; c < k; c++) {
            dequeue(&q, &x);
            enqueue(&q, x);
        }
        dequeue(&q, &x);
        printf(" %d", x);
    }
    dequeue(&q, &x);
    printf("\nОстанньою залишається особа №%d\n", x);
    destroy_queue(&q);
}


/* Демонстрація спроби додати елемент у заповнену чергу. */
void test_full(void)
{
    Queue q;
    int i, added = 0;

    init_queue(&q);
    printf("--- Спроба додати елемент у заповнену чергу ---\n");
    for (i = 1; i <= QUEUE_SIZE; i++) {
        added += enqueue(&q, i);
    }
    printf("Додано елементів: %d\n", added);
    if (!enqueue(&q, QUEUE_SIZE + 1)) {
        printf("Черга заповнена, додавання неможливе\n");
    }
    destroy_queue(&q);
}

/* Демонстрація роботи з порожньою чергою. */
void test_empty(void)
{
    Queue q;
    int x;

    init_queue(&q);
    printf("--- Спроба видалити елемент з порожньої черги ---\n");
    if (!dequeue(&q, &x)) {
        printf("Черга порожня, видалення неможливе\n");
    }
    destroy_queue(&q);
}

int main(void)
{
    int n, k;

    test_empty();
    test_full();

    printf("\n--- Задача Йосифа Флавія ---\n");
    printf("Введіть n та k (через пробіл): ");
    if (scanf("%d %d", &n, &k) != 2 || n < 1 || k < 1) {
        n = 7;
        k = 3;
        printf("\nНекоректне введення, взято n = %d, k = %d", n, k);
    }
    printf("\nn = %d, k = %d\n", n, k);
    josephus(n, k);
    return 0;
}
