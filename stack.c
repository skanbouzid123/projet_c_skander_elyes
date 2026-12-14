#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

Stack *createStack(void)
{
    Stack *s = malloc(sizeof(Stack));
    if (s == NULL) {
        printf("Memory allocation error\n");
        exit(1);
    }
    s->top = NULL;
    return s;
}

int isEmptyStack(Stack *s)
{
    return s->top == NULL;
}

/* the new node becomes the top of the stack */
void push(Stack *s, Packet x)
{
    StackNode *node = malloc(sizeof(StackNode));
    if (node == NULL) {
        printf("Memory allocation error\n");
        exit(1);
    }
    node->packet = x;
    node->next = s->top;
    s->top = node;
}

/* remove the top node (the stack must not be empty) */
Packet pop(Stack *s)
{
    StackNode *old = s->top;
    Packet p = old->packet;

    s->top = old->next;
    free(old);
    return p;
}

Packet topStack(Stack *s)
{
    return s->top->packet;
}

void freeStack(Stack *s)
{
    while (!isEmptyStack(s))
        pop(s);
    free(s);
}
