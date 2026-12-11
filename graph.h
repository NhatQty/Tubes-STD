// graph.h - ADT Graph berbobot untuk Realm Map (adjacency list)
#ifndef GRAPH_H
#define GRAPH_H

#include "types.h"

struct Edge {
    int tujuan;
    int biayaJalan;
    Edge *next;
};

struct Stage {
    int id;
    string nama;
    TipeStage tipe;
    int biayaMasuk;
    int tingkat;
    int levelMin;
    bool terbuka;
    bool selesai;
    Edge *edge;
    Stage *next;
};

struct Graph {
    Stage *first;
    int jumlah;
};

void initGraph(Graph &g);
void tambahStage(Graph &g, int id, string nama, TipeStage tipe,
                 int biayaMasuk, int tingkat, int levelMin, bool terbuka);
bool hubungkanStage(Graph &g, int asal, int tujuan, int biayaJalan);
Stage* cariStage(Graph &g, int id);
void tampilkanPeta(Graph g, int posisi);
int biayaMasukEfektif(Stage *s);
bool bisaMenuju(Graph &g, Player p, int tujuan, int &totalBiaya);
int cariRuteTermurah(Graph &g, int asal, int tujuan, int *rute, int &panjang);
void bukaStageBerikutnya(Graph &g, int idSelesai);
bool selesaikanStage(Graph &g, Player &p, int id);
bool cekGameOver(Graph &g, Player p);
void hapusGraph(Graph &g);

#endif
