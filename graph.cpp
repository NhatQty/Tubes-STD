
#include <iostream>
#include <climits>
#include "graph.h"
#include "game.h"

using namespace std;

void initGraph(Graph &g) {
    g.first = NULL;
    g.jumlah = 0;
}

Stage* cariStage(Graph &g, int id) {
    Stage *p = g.first;
    while (p != NULL) {
        if (p->id == id) return p;
        p = p->next;
    }
    return NULL;
}

void tambahStage(Graph &g, int id, string nama, TipeStage tipe,
                 int biayaMasuk, int tingkat, int levelMin, bool terbuka) {
    if (cariStage(g, id) != NULL) return;
    Stage *baru = new Stage;
    baru->id = id;
    baru->nama = nama;
    baru->tipe = tipe;
    baru->biayaMasuk = biayaMasuk;
    baru->tingkat = tingkat;
    baru->levelMin = levelMin;
    baru->terbuka = terbuka;
    baru->selesai = false;
    baru->edge = NULL;
    baru->next = NULL;

    if (g.first == NULL) g.first = baru;
    else {
        Stage *p = g.first;
        while (p->next != NULL) p = p->next;
        p->next = baru;
    }
    g.jumlah++;
}

static bool tambahEdgeSatuArah(Stage *asal, int tujuan, int biaya) {
    for (Edge *e = asal->edge; e != NULL; e = e->next)
        if (e->tujuan == tujuan) return false;

    Edge *baru = new Edge;
    baru->tujuan = tujuan;
    baru->biayaJalan = biaya;
    baru->next = asal->edge;
    asal->edge = baru;
    return true;
}

bool hubungkanStage(Graph &g, int asal, int tujuan, int biayaJalan) {
    Stage *a = cariStage(g, asal), *b = cariStage(g, tujuan);
    if (!a || !b || asal == tujuan || biayaJalan < 0) return false;

    for (Edge *e = a->edge; e; e = e->next)
        if (e->tujuan == tujuan) return false;

    for (Edge *e = b->edge; e; e = e->next)
        if (e->tujuan == asal) return false;

    tambahEdgeSatuArah(a, tujuan, biayaJalan);
    tambahEdgeSatuArah(b, asal, biayaJalan);
    return true;
}

static const char* namaTipe(TipeStage t) {
    if (t == CAMP) return "Camp";
    if (t == BOSS) return "Boss";
    return "Biasa";
}

void tampilkanPeta(Graph g, int posisi) {
    cout << "\n========== REALM MAP: VALENTHIA ==========\n";
    for (Stage *s = g.first; s != NULL; s = s->next) {
        cout << "Stage " << s->id << " - " << s->nama << " (" << namaTipe(s->tipe) << ")";
        if (s->id == posisi) cout << " [POSISI]";
        if (s->selesai) cout << " [SELESAI]";
        else if (s->terbuka) cout << " [TERBUKA]";
        else cout << " [TERKUNCI]";
        cout << " | Masuk " << s->biayaMasuk << " | Tingkat " << s->tingkat
             << " | Level min " << s->levelMin << "\n  Jalur: ";
        if (!s->edge) cout << "tidak ada";
        for (Edge *e = s->edge; e; e = e->next)
            cout << e->tujuan << " (energi " << e->biayaJalan << ") ";
        cout << "\n";
    }
    cout << "==========================================\n";
}

int biayaMasukEfektif(Stage *s) {
    if (!s || s->tipe == CAMP) return 0;
    return s->selesai ? s->biayaMasuk / 2 : s->biayaMasuk;
}

bool bisaMenuju(Graph &g, Player p, int tujuan, int &totalBiaya) {
    Stage *target = cariStage(g, tujuan);
    Stage *asal = cariStage(g, p.posisi);
    if (!target || !asal || !target->terbuka || p.level < target->levelMin) return false;

    int biayaJalan = 0;
    if (tujuan != p.posisi) {
        bool tetangga = false;
        for (Edge *e = asal->edge; e; e = e->next)
            if (e->tujuan == tujuan) {
                biayaJalan = e->biayaJalan;
                tetangga = true;
                break;
            }
        if (!tetangga) return false;
    }
    totalBiaya = biayaJalan + biayaMasukEfektif(target);
    return p.energi >= totalBiaya;
}

int cariRuteTermurah(Graph &g, int asal, int tujuan, int *rute, int &panjang) {
    panjang = 0;
    if (!cariStage(g, asal) || !cariStage(g, tujuan) || g.jumlah <= 0) return -1;

    const int MAXV = 100;
    if (g.jumlah > MAXV) return -1;

    int id[MAXV], dist[MAXV], prev[MAXV];
    bool diproses[MAXV];
    int n = 0;

    for (Stage *s = g.first; s; s = s->next) {
        id[n] = s->id;
        dist[n] = INT_MAX;
        prev[n] = -1;
        diproses[n] = false;
        n++;
    }

    int awal = -1, akhir = -1;
    for (int i = 0; i < n; i++) {
        if (id[i] == asal) awal = i;
        if (id[i] == tujuan) akhir = i;
    }

    dist[awal] = 0;

    for (int iter = 0; iter < n; iter++) {
        int u = -1, nilai = INT_MAX;
        for (int i = 0; i < n; i++)
            if (!diproses[i] && dist[i] < nilai) {
                nilai = dist[i];
                u = i;
            }

        if (u == -1) break;
        diproses[u] = true;

        Stage *su = cariStage(g, id[u]);
        for (Edge *e = su->edge; e; e = e->next) {
            int v = -1;
            for (int j = 0; j < n; j++)
                if (id[j] == e->tujuan) {
                    v = j;
                    break;
                }

            if (v != -1 && !diproses[v] && dist[u] != INT_MAX &&
                dist[u] + e->biayaJalan + biayaMasukEfektif(cariStage(g, e->tujuan)) < dist[v]) {
                dist[v] = dist[u] + e->biayaJalan + biayaMasukEfektif(cariStage(g, e->tujuan));
                prev[v] = u;
            }
        }
    }

    if (dist[akhir] == INT_MAX) return -1;

    int balik[MAXV], k = 0;
    for (int at = akhir; at != -1 && k < MAXV; at = prev[at])
        balik[k++] = id[at];

    for (int i = k - 1; i >= 0; i--)
        rute[panjang++] = balik[i];

    return dist[akhir];
}

void bukaStageBerikutnya(Graph &g, int idSelesai) {
    Stage *s = cariStage(g, idSelesai);
    if (!s) return;

    for (Edge *e = s->edge; e; e = e->next) {
        Stage *tetangga = cariStage(g, e->tujuan);
        if (tetangga) tetangga->terbuka = true;
    }
}

bool selesaikanStage(Graph &g, Player &p, int id) {
    Stage *s = cariStage(g, id);
    if (!s) return false;

    if (!s->selesai) {
        s->selesai = true;
        tambahEnergi(p, 3);
        bukaStageBerikutnya(g, id);
        return true;
    }
    return false;
}

bool cekGameOver(Graph &g, Player p) {
    Stage *pos = cariStage(g, p.posisi);
    if (!pos) return true;
    if (pos->tipe == CAMP && p.campTersisa > 0) return false;

    int biayaUlang = biayaMasukEfektif(pos);
    if (pos->tipe != CAMP && p.energi >= biayaUlang) return false;

    for (Edge *e = pos->edge; e; e = e->next) {
        Stage *t = cariStage(g, e->tujuan);
        if (!t || !t->terbuka || p.level < t->levelMin) continue;

        int biaya = e->biayaJalan + biayaMasukEfektif(t);
        if (p.energi >= biaya && (t->tipe != CAMP || p.campTersisa > 0))
            return false;
    }
    return true;
}

void hapusGraph(Graph &g) {
    Stage *s = g.first;
    while (s) {
        Edge *e = s->edge;
        while (e) {
            Edge *hapus = e;
            e = e->next;
            delete hapus;
        }
        Stage *hapusStage = s;
        s = s->next;
        delete hapusStage;
    }
    g.first = NULL;
    g.jumlah = 0;
}
