#ifndef STACK_H
#define STACK_H

#include "packet.h"

typedef struct StackNode {
    Packet packet;
    struct StackNode *next;
} StackNode;

typedef struct {
    StackNode *top;
} Stack;

Stack *createStack(void);
int isEmptyStack(Stack *s);
void push(Stack *s, Packet x);
Packet pop(Stack *s);
Packet topStack(Stack *s);
void freeStack(Stack *s);

#endif
