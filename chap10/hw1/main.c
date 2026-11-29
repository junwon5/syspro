#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *next;
};

void push(struct node *top, int data)
{
    struct node *n = (struct node *)malloc(sizeof(struct node));
    n->data = data;
    n->next = top->next;
    top->next = n;
}

int pop(struct node *top)
{
    struct node *t = top->next;
    int data;
    if (t == NULL)
        return -1;
    data = t->data;
    top->next = t->next;
    free(t);
    return data;
}

int main(void)
{
    struct node head = {0, NULL};
    struct node *p;
    int n;

    while (scanf("%d", &n) == 1 && n > 0)
        push(&head, n);

    printf("Print stack\n");
    for (p = head.next; p != NULL; p = p->next)
        printf("%d\n", p->data);

    return 0;
}
