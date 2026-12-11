// queue.cpp - Implementasi Queue FIFO dengan linked list 
#include <iostream>
#include "queue.h"

using namespace std;

void initQueue(QueueMonster &q) {
    q.head = NULL;
    q.tail = NULL;
    q.jumlah = 0;
}

bool isEmptyQueue(const QueueMonster &q) {
    return q.head == NULL;
}

void enqueue(QueueMonster &q, Monster m) {
    NodeMonster *baru = new NodeMonster;
    baru->info = m;
    baru->next = NULL;
    if (q.tail == NULL) {
        q.head = baru;             // antrean kosong: node baru jadi head sekaligus tail
    } else {
        q.tail->next = baru;       // sambung di belakang tail lama
    }
    q.tail = baru;
    q.jumlah++;
}

bool dequeue(QueueMonster &q, Monster &keluar) {
    if (q.head == NULL) {
        return false;
    }
    NodeMonster *hapus = q.head;
    keluar = hapus->info;
    q.head = hapus->next;
    if (q.head == NULL) {
        q.tail = NULL;             // antrean jadi kosong: tail ikut dikosongkan
    }
    delete hapus;
    q.jumlah--;
    return true;
}

bool peek(const QueueMonster &q, Monster &depan) {
    if (q.head == NULL) {
        return false;
    }
    depan = q.head->info;              // hanya menyalin isi, node tidak dilepas
    return true;
}

void tampilAntrean(const QueueMonster &q) {
    if (q.head == NULL) {
        cout << "Antrean kosong.\n";
        return;
    }
    cout << "Antrean monster (" << q.jumlah << "):\n";
    int no = 1;
    NodeMonster *p = q.head;
    while (p != NULL) {
        cout << " " << no << ". " << p->info.nama << " ["
             << namaElemen(p->info.elemen) << "] HP " << p->info.hp
             << " DMG " << p->info.damage << "\n";
        p = p->next;
        no++;
    }
}

void kosongkanQueue(QueueMonster &q) {
    Monster buang;
    while (dequeue(q, buang)) {
        // dequeue terus sampai antrean kosong
    }
}
