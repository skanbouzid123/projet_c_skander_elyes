#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

Queue *createQueue(void)
{
    Queue *q = malloc(sizeof(Queue));
    if (q == NULL) {
        printf("Memory allocation error\n");
        exit(1);
    }
    q->front = NULL;
    q->rear = NULL;
    return q;
}

int isEmptyQueue(Queue *q)
{
    return q->front == NULL;
}

/* add at the rear */
void enqueue(Queue *q, Packet x)
{
    QueueNode *node = malloc(sizeof(QueueNode));
    if (node == NULL) {
        printf("Memory allocation error\n");
        exit(1);
    }
    node->packet = x;
    node->next = NULL;

    if (isEmptyQueue(q)) {
        q->front = node;
        q->rear = node;
    } else {
        q->rear->next = node;
        q->rear = node;
    }
}

/* remove from the front.
   must not be called on an empty queue (check with isEmptyQueue first) */
Packet dequeue(Queue *q)
{
    QueueNode *old = q->front;
    Packet p = old->packet;

    q->front = old->next;
    /* if we removed the last element, rear must also become NULL */
    if (q->front == NULL)
        q->rear = NULL;

    free(old);
    return p;
}

Packet frontQueue(Queue *q)
{
    return q->front->packet;
}

void freeQueue(Queue *q)
{
    while (!isEmptyQueue(q))
        dequeue(q);
    free(q);
}
