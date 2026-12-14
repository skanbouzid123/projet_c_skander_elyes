#include <stdio.h>
#include "packet.h"

void displayPacket(Packet p)
{
    if (p.priority == 1)
        printf("[ID: %d | urgent | %s]\n", p.id, p.data);
    else
        printf("[ID: %d | normal | %s]\n", p.id, p.data);
}
