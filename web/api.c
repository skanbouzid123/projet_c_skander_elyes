/* Small bridge between the web page and our C code.
   The page calls these functions; they only use the stack and queue
   functions of the project (push, pop, enqueue, dequeue...). */
#include <string.h>
#include "../stack.h"
#include "../queue.h"

static Stack *urgent;
static Queue *normal;
static char buf[50];        /* the page writes the packet data here */
static Packet last;         /* last transmitted packet */

char *api_buf(void) { return buf; }

void api_init(void)
{
    urgent = createStack();
    normal = createQueue();
}

void api_reset(void)
{
    freeStack(urgent);
    freeQueue(normal);
    api_init();
}

/* priority: 0 = normal, 1 = urgent. The data is read from buf. */
void api_receive(int id, int priority)
{
    Packet p;
    p.id = id;
    p.priority = priority;
    strncpy(p.data, buf, sizeof(p.data) - 1);
    p.data[sizeof(p.data) - 1] = '\0';

    if (priority == 1)
        push(urgent, p);
    else
        enqueue(normal, p);
}

/* same rule as transmitPacket: 1 = urgent sent, 2 = normal sent, 0 = nothing */
int api_transmit(void)
{
    if (!isEmptyStack(urgent)) {
        last = pop(urgent);
        return 1;
    }
    if (!isEmptyQueue(normal)) {
        last = dequeue(normal);
        return 2;
    }
    return 0;
}

int api_last_id(void) { return last.id; }
char *api_last_data(void) { return last.data; }

/* reading the structures to draw them (top -> bottom, front -> rear) */
int api_stack_count(void)
{
    int n = 0;
    StackNode *s;
    for (s = urgent->top; s != NULL; s = s->next)
        n++;
    return n;
}

int api_queue_count(void)
{
    int n = 0;
    QueueNode *q;
    for (q = normal->front; q != NULL; q = q->next)
        n++;
    return n;
}

static StackNode *stackAt(int i)
{
    StackNode *s = urgent->top;
    while (i-- > 0)
        s = s->next;
    return s;
}

static QueueNode *queueAt(int i)
{
    QueueNode *q = normal->front;
    while (i-- > 0)
        q = q->next;
    return q;
}

int api_stack_id(int i) { return stackAt(i)->packet.id; }
char *api_stack_data(int i) { return stackAt(i)->packet.data; }
int api_queue_id(int i) { return queueAt(i)->packet.id; }
char *api_queue_data(int i) { return queueAt(i)->packet.data; }
