#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

void addq(struct node *head, struct node *tail, int data)
{
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = data;
    n->next = NULL;
    if (head->next == NULL)
        head->next = n;
    else
        tail->next->next = n;
    tail->next = n;
}

int delete(struct node *head, struct node *tail)
{
    struct node *t = head->next;
    int data;
    if (t == NULL)
        return -1;
    data = t->data;
    head->next = t->next;
    if (head->next == NULL)
        tail->next = NULL;
    free(t);
    return data;
}

int main(void)
{
    struct node head = {0, NULL};
    struct node tail = {0, NULL};
    int n, d;

    while (scanf("%d", &n) == 1 && n > 0)
        addq(&head, &tail, n);

    printf("Print queue\n");
    while ((d = delete(&head, &tail)) != -1)
        printf("%d\n", d);

    return 0;
}
