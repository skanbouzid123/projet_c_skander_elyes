#ifndef ROUTER_H
#define ROUTER_H

#include "stack.h"
#include "queue.h"

void receivePacket(Stack *urgent, Queue *normal);
void transmitPacket(Stack *urgent, Queue *normal);
void displayRouterState(Stack *urgent, Queue *normal);
void loadDemo(Stack *urgent, Queue *normal);
void simulateRouting(Stack *urgent, Queue *normal);

#endif
