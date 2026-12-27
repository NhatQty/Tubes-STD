
#ifndef QUEUE_H
#define QUEUE_H

#include "types.h"

struct NodeMonster {
    Monster info;
    NodeMonster *next;
};

struct QueueMonster {
    NodeMonster *head;
    NodeMonster *tail;
    int jumlah;
};

void initQueue(QueueMonster &q);
bool isEmptyQueue(const QueueMonster &q);
void enqueue(QueueMonster &q, Monster m);
bool dequeue(QueueMonster &q, Monster &keluar);
void tampilAntrean(const QueueMonster &q);
bool peek(const QueueMonster &q, Monster &depan);

void kosongkanQueue(QueueMonster &q);

#endif
