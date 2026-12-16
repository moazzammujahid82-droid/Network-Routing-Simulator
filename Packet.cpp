#ifndef PACKET_CPP
#define PACKET_CPP

#include "Common.cpp"


const int QCAP = 4;  

const char* const PRIORITY_NAME[3] = {"HIGH (video call)", "NORMAL", "LOW"};

struct Packet {
    int id;
    int src;          
    int dest;         
    int priority;     
    int hops;        
    bool delayed;     
};

Packet makePacket(int id, int src, int dest, int priority) {
    Packet p;
    p.id = id;
    p.src = src;
    p.dest = dest;
    p.priority = priority;
    p.hops = 0;
    p.delayed = false;
    return p;
}

struct PacketQueue {
    Packet items[QCAP];
    int front;        
    int count;        
};

void queueInit(PacketQueue &q) {
    q.front = 0;
    q.count = 0;
}

bool queueIsEmpty(const PacketQueue &q) {
    return q.count == 0;
}

bool queueIsFull(const PacketQueue &q) {
    return q.count == QCAP;
}

bool queueEnqueue(PacketQueue &q, const Packet &p) {

    if (queueIsFull(q)) {
        return false;
    }

    int rear = (q.front + q.count) % QCAP;   
    q.items[rear] = p;
    q.count++;
    return true;
}

Packet queueDequeue(PacketQueue &q) {

    Packet p = q.items[q.front];
    q.front = (q.front + 1) % QCAP;          
    q.count--;
    return p;
}

Packet& queueAt(PacketQueue &q, int i) {

    return q.items[(q.front + i) % QCAP];
}

struct Buffer {
    PacketQueue q[3];   
};

void bufferInit(Buffer &b) {

    for (int k = 0; k < 3; k++) {
        queueInit(b.q[k]);
    }
}

bool bufferPush(Buffer &b, const Packet &p) {

    if (p.priority < 0 || p.priority > 2) {
        return false;
    }

    return queueEnqueue(b.q[p.priority], p);
}

bool bufferIsEmpty(const Buffer &b) {

    return queueIsEmpty(b.q[0]) && queueIsEmpty(b.q[1]) && queueIsEmpty(b.q[2]);
}

int bufferTotal(const Buffer &b) {

    return b.q[0].count + b.q[1].count + b.q[2].count;
}

Packet bufferPop(Buffer &b) {

    for (int k = 0; k < 3; k++) {
        if (!queueIsEmpty(b.q[k])) {
            return queueDequeue(b.q[k]);
        }
    }

    return makePacket(-1, -1, -1, 0);   
}

#endif
