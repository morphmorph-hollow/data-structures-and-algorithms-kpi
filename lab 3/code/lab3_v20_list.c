#include <stdio.h>
#include <stdlib.h>

/* Лабораторна робота 3, варіант 20, програма 2: черга на основі однозв'язного списку.
   Задача: Йосиф Флавій, вибуває кожна k-та особа, вивести порядок вибування. */

/* ===== Реалізація черги: однозв'язний список із вказівниками на голову і хвіст ===== */
typedef struct Node {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head; /* перший елемент (звідси забираємо) */
    Node *tail; /* останній елемент (сюди додаємо) */
} Queue;

void init_queue(Queue *q)
{
    q->head = NULL;
    q->tail = NULL;
}

int is_empty(const Queue *q)
{
    return q->head == NULL;
}

/* Черга на списку обмежена лише пам'яттю, тому вона ніколи не «заповнена». */
int is_full(const Queue *q)
{
    (void)q;
    return 0;
}

/* Додає елемент у кінець черги. Повертає 1 при успіху, 0 якщо не вдалося виділити пам'ять. */
int enqueue(Queue *q, int value)
{
    Node *node = (Node *)malloc(sizeof(Node));

    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->next = NULL;
    if (q->tail == NULL) {
        q->head = node;
    } else {
        q->tail->next = node;
    }
    q->tail = node;
    return 1;
}

/* Забирає елемент з початку черги. Повертає 1 при успіху, 0 якщо черга порожня. */
int dequeue(Queue *q, int *value)
{
    Node *node;

    if (is_empty(q)) {
        return 0;
    }
    node = q->head;
    *value = node->value;
    q->head = node->next;
    if (q->head == NULL) {
        q->tail = NULL;
    }
    free(node); /* звільняємо пам'ять видаленого вузла */
    return 1;
}

/* Дивиться на перший елемент, не видаляючи його. */
int peek_front(const Queue *q, int *value)
{
    if (is_empty(q)) {
        return 0;
    }
    *value = q->head->value;
    return 1;
}

/* Звільняє всі вузли, що залишились у черзі. */
void destroy_queue(Queue *q)
{
    int x;

    while (dequeue(q, &x)) {
    }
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


/* Демонстрація великої черги: для списку обмеження розміру немає. */
void test_full(void)
{
    Queue q;
    int i, added = 0;

    init_queue(&q);
    printf("--- Додавання великої кількості елементів (черга на списку) ---\n");
    for (i = 1; i <= 101; i++) {
        added += enqueue(&q, i);
    }
    printf("Додано елементів: %d, черга заповнена: %s\n", added, is_full(&q) ? "так" : "ні");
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
