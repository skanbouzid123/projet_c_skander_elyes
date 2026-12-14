#include <stdio.h>
#include <string.h>
#include "router.h"

/* empties the rest of the input line (after scanf) */
static void clearLine(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void receivePacket(Stack *urgent, Queue *normal)
{
    Packet p;

    printf("Packet ID: ");
    while (scanf("%d", &p.id) != 1) {
        clearLine();
        printf("Please enter a number: ");
    }

    printf("Priority (0 = normal, 1 = urgent): ");
    while (scanf("%d", &p.priority) != 1 || (p.priority != 0 && p.priority != 1)) {
        clearLine();
        printf("Priority must be 0 or 1: ");
    }
    clearLine();

    printf("Data: ");
    if (fgets(p.data, sizeof(p.data), stdin) == NULL)
        p.data[0] = '\0';
    /* remove the '\n' kept by fgets, or drop the rest if the text was too long */
    if (strchr(p.data, '\n') != NULL)
        p.data[strcspn(p.data, "\n")] = '\0';
    else
        clearLine();

    if (p.priority == 1) {
        push(urgent, p);
        printf("Packet %d added to the urgent stack.\n", p.id);
    } else {
        enqueue(normal, p);
        printf("Packet %d added to the normal queue.\n", p.id);
    }
}

/* urgent packets always go first */
void transmitPacket(Stack *urgent, Queue *normal)
{
    Packet p;

    if (!isEmptyStack(urgent)) {
        p = pop(urgent);
        printf("Transmitted (urgent): ");
        displayPacket(p);
    } else if (!isEmptyQueue(normal)) {
        p = dequeue(normal);
        printf("Transmitted (normal): ");
        displayPacket(p);
    } else {
        printf("No packet to transmit.\n");
    }
}

void displayRouterState(Stack *urgent, Queue *normal)
{
    StackNode *s;
    QueueNode *q;

    printf("\n--- Router state ---\n");

    printf("Urgent stack (top -> bottom):\n");
    if (isEmptyStack(urgent))
        printf("  (empty)\n");
    for (s = urgent->top; s != NULL; s = s->next) {
        printf("  ");
        displayPacket(s->packet);
    }

    printf("Normal queue (front -> rear):\n");
    if (isEmptyQueue(normal))
        printf("  (empty)\n");
    for (q = normal->front; q != NULL; q = q->next) {
        printf("  ");
        displayPacket(q->packet);
    }
    printf("--------------------\n");
}

void simulateRouting(Stack *urgent, Queue *normal)
{
    int choice = -1;

    while (choice != 0) {
        printf("\n=== Packet Management Menu ===\n");
        printf("1. Receive a new packet\n");
        printf("2. Transmit a packet\n");
        printf("3. Display router state\n");
        printf("0. Quit\n");
        printf("Your choice: ");

        if (scanf("%d", &choice) != 1) {
            if (feof(stdin))
                break;
            clearLine();
            printf("Invalid choice.\n");
            choice = -1;
            continue;
        }
        clearLine();

        switch (choice) {
        case 1:
            receivePacket(urgent, normal);
            break;
        case 2:
            transmitPacket(urgent, normal);
            break;
        case 3:
            displayRouterState(urgent, normal);
            break;
        case 0:
            printf("Bye.\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    }
}
