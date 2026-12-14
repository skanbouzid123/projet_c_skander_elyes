#include <stdio.h>
#include <stdlib.h>
#include "screen.h"

void clearScreen(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* the stack is drawn vertically, the top node first */
static void drawStack(Stack *s)
{
    StackNode *n;

    printf(" URGENT STACK (LIFO)\n");
    if (isEmptyStack(s)) {
        printf("   (empty)   top = NULL\n");
        return;
    }
    printf("          +--------+\n");
    for (n = s->top; n != NULL; n = n->next) {
        if (n == s->top)
            printf("   top -> | P%-5d |\n", n->packet.id);
        else
            printf("          | P%-5d |\n", n->packet.id);
        printf("          +--------+\n");
    }
}

/* the queue is drawn horizontally, from front to rear */
static void drawQueue(Queue *q)
{
    QueueNode *n;

    printf(" NORMAL QUEUE (FIFO)\n");
    if (isEmptyQueue(q)) {
        printf("   (empty)   front = rear = NULL\n");
        return;
    }

    printf("            ");
    for (n = q->front; n != NULL; n = n->next)
        printf("+--------+   ");
    printf("\n");

    printf(" front ->   ");
    for (n = q->front; n != NULL; n = n->next) {
        printf("| P%-5d |", n->packet.id);
        if (n->next != NULL)
            printf("-->");
    }
    printf(" <- rear\n");

    printf("            ");
    for (n = q->front; n != NULL; n = n->next)
        printf("+--------+   ");
    printf("\n");
}

void drawRouter(Stack *urgent, Queue *normal)
{
    printf("\n================ ROUTER ================\n\n");
    drawStack(urgent);
    printf("\n");
    drawQueue(normal);

    printf("\n Next packet to transmit: ");
    if (!isEmptyStack(urgent))
        printf("P%d (urgent stack)\n", topStack(urgent).id);
    else if (!isEmptyQueue(normal))
        printf("P%d (normal queue)\n", frontQueue(normal).id);
    else
        printf("none\n");
    printf("========================================\n");
}
