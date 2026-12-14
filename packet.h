#ifndef PACKET_H
#define PACKET_H

typedef struct Packet {
    int id;          /* unique packet identifier */
    int priority;    /* 0 = normal, 1 = urgent */
    char data[50];   /* symbolic packet data */
} Packet;

void displayPacket(Packet p);

#endif
