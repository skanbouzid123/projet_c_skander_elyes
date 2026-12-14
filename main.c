#include "router.h"

int main(void)
{
    Stack *urgent = createStack();
    Queue *normal = createQueue();

    simulateRouting(urgent, normal);

    /* free the packets that were never transmitted */
    freeStack(urgent);
    freeQueue(normal);
    return 0;
}
