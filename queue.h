// queue.h - Queue monster (struktur LINIER) berbasis linked list dengan head & tail
#ifndef QUEUE_H
#define QUEUE_H

#include "types.h"

struct NodeMonster {
    Monster info;
    NodeMonster *next;
};

struct QueueMonster {
    NodeMonster *head;   // depan: monster yang dilawan berikutnya
    NodeMonster *tail;   // belakang: tempat enqueue
    int jumlah;
};

// ---- Operasi primitif ----
void initQueue(QueueMonster &q);                   // O(1)
bool isEmptyQueue(QueueMonster q);                 // O(1)
void enqueue(QueueMonster &q, Monster m);          // O(1)
bool dequeue(QueueMonster &q, Monster &keluar);    // O(1), false jika kosong
void tampilAntrean(QueueMonster q);                // O(n), dari depan ke belakang

// ---- Operasi pendukung ----
void kosongkanQueue(QueueMonster &q);              // O(n), dequeue sampai kosong

#endif
