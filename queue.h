#ifndef QUEUE_H
#define QUEUE_H

#include "packet.h"

typedef struct QueueNode {
    Packet packet;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;   /* next packet to leave */
    QueueNode *rear;    /* last packet that arrived */
} Queue;

Queue *createQueue(void);
int isEmptyQueue(Queue *q);
void enqueue(Queue *q, Packet x);
Packet dequeue(Queue *q);
Packet frontQueue(Queue *q);
void freeQueue(Queue *q);

#endif
