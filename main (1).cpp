// main.cpp - Integrasi Realm Map (Graph), Stage Wave (Queue), dan progres pemain
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "types.h"
#include "game.h"
#include "graph.h"
using namespace std;

void bangunRealm(Graph &g) {
    initGraph(g);
    tambahStage(g, 1, "Gerbang Valenthia", BIASA, 8, 1, 1, true);
    tambahStage(g, 2, "Hutan Gelap", BIASA, 10, 2, 1, false);
    tambahStage(g, 3, "Gua Api", BIASA, 15, 3, 1, false);
    tambahStage(g, 4, "Kamp Pemburu", CAMP, 0, 0, 1, false);
    tambahStage(g, 5, "Benteng Raja", BOSS, 25, 4, 3, false);
    hubungkanStage(g, 1, 2, 3);
    hubungkanStage(g, 1, 3, 5);
    hubungkanStage(g, 2, 4, 2);
    hubungkanStage(g, 3, 5, 4);
    hubungkanStage(g, 4, 5, 3);
}

void menuUpgrade(Player &p) {
    cout << "\n=== UPGRADE SENJATA ===\n";
    for (int i = 0; i < 2; i++) {
        int biaya = BIAYA_UPGRADE_X * p.senjata[i].level;
        cout << i + 1 << ". " << p.senjata[i].nama << " (Lv " << p.senjata[i].level
             << ", damage " << damageSenjata(p.senjata[i]) << ")";
        if (p.senjata[i].level >= LEVEL_MAKS_SENJATA) cout << " [MAX]";
        else cout << " | biaya " << biaya << " material";
        cout << "\n";
    }
    cout << "0. Kembali\n";
    int pilih;
    if (!bacaInt("Pilih senjata: ", pilih)) return;
    if (pilih == 1 || pilih == 2) upgradeSenjata(p, pilih - 1);
    else if (pilih != 0) cout << "Pilihan tidak valid.\n";
}

void tampilRuteBoss(Graph &g, Player p) {
    int rute[100], panjang = 0;
    int biaya = cariRuteTermurah(g, p.posisi, 5, rute, panjang);
    if (biaya < 0) { cout << "Tidak ada rute menuju Boss.\n"; return; }
    cout << "Rute termurah berdasarkan biaya jalur: ";
    for (int i = 0; i < panjang; i++) {
        cout << rute[i];
        if (i + 1 < panjang) cout << " -> ";
    }
    cout << " | total biaya perjalanan (jalan + masuk) " << biaya << " energy.\n";
    cout << "Biaya sudah mencakup jalur dan biaya masuk efektif setiap stage tujuan.\n";
}

int main() {
    srand((unsigned int) time(NULL));
    Graph realm;
    Player pemain;
    bangunRealm(realm);
    initPlayer(pemain);

    bool selesai = false;
    cout << "==============================================\n";
    cout << "       DUNGEON REALM: VALENTHIA (CONSOLE)      \n";
    cout << "==============================================\n";
    cout << "Jelajahi stage, kelola energy, dan kalahkan Raja Benteng!\n";

    while (!selesai) {
        Stage *pos = cariStage(realm, pemain.posisi);
        if (!pos) { cout << "Kesalahan: posisi stage tidak ditemukan.\n"; break; }
        cout << "\n=== POSISI: Stage " << pos->id << " - " << pos->nama << " ===\n";
        tampilStatus(pemain);
        cout << "\n1. Lihat Realm Map\n2. Pilih stage terhubung / masuk ulang\n"
             << "3. Cari rute termurah ke Boss\n4. Upgrade senjata\n5. Status pemain\n";
        if (pos->tipe == CAMP) cout << "6. Gunakan Camp (pulihkan HP dan energy)\n";
        cout << "0. Keluar\n";
        int pilihan;
        if (!bacaInt("Pilihan: ", pilihan)) { cout << "Input berakhir. Program ditutup.\n"; break; }

        if (pilihan == 0) { selesai = true; }
        else if (pilihan == 1) { tampilkanPeta(realm, pemain.posisi); }
        else if (pilihan == 2) {
            cout << "\nStage yang dapat dipilih:\n";
            cout << "0. Batal\n";
            cout << pemain.posisi << ". Masuk ulang stage saat ini";
            if (pos->selesai && pos->tipe != CAMP) cout << " (farming, biaya masuk separuh)";
            cout << "\n";
            for (Edge *e = pos->edge; e; e = e->next) {
                Stage *t = cariStage(realm, e->tujuan);
                if (t && t->terbuka) {
                    cout << t->id << ". " << t->nama << " | jalan " << e->biayaJalan
                         << " + masuk " << biayaMasukEfektif(t)
                         << " | level min " << t->levelMin;
                    if (pemain.level < t->levelMin) cout << " [LEVEL KURANG]";
                    cout << "\n";
                }
            }
            int tujuan;
            if (!bacaInt("Masukkan ID stage: ", tujuan)) { selesai = true; continue; }
            if (tujuan == 0) continue;
            int biaya = 0;
            if (!bisaMenuju(realm, pemain, tujuan, biaya)) {
                Stage *target = cariStage(realm, tujuan);
                if (!target) cout << "Stage tidak ditemukan.\n";
                else if (!target->terbuka) cout << "Stage masih terkunci. Selesaikan stage tetangganya terlebih dahulu.\n";
                else if (pemain.level < target->levelMin) cout << "Level pemain belum memenuhi syarat.\n";
                else if (tujuan != pemain.posisi) cout << "Stage bukan tetangga dari posisi saat ini.\n";
                else cout << "Energy tidak cukup.\n";
                continue;
            }
            Stage *target = cariStage(realm, tujuan);
            int posisiAsal = pemain.posisi;
            bool farming = target->selesai && target->tipe != CAMP;
            if (!kurangiEnergi(pemain, biaya)) { cout << "Energy tidak cukup.\n"; continue; }
            pemain.posisi = tujuan;
            cout << "Memasuki " << target->nama << ". Energy tersisa: " << pemain.energi << "\n";

            if (target->tipe == CAMP) {
                if (!target->selesai) {
                    target->selesai = true;
                    bukaStageBerikutnya(realm, target->id);
                    cout << "Camp pertama kali dikunjungi. Stage tetangga terbuka.\n";
                }
                cout << "Camp tidak memiliki wave monster.\n";
                if (pemain.campTersisa > 0) {
                    int pakai;
                    if (!bacaInt("Gunakan jatah camp sekarang? (1=ya, 0=tidak): ", pakai)) { selesai = true; continue; }
                    if (pakai == 1) pakaiCamp(pemain);
                } else cout << "Jatah camp sudah habis.\n";
            } else {
                HasilStage hasil = mulaiStageWave(pemain, target->tingkat, target->tipe, farming);
                if (hasil == STAGE_MENANG) {
                    bool pertama = selesaikanStage(realm, pemain, tujuan);
                    if (target->tipe == BOSS) {
                        cout << "\nSELAMAT! Raja Benteng dikalahkan. Realm Valenthia berhasil diselesaikan!\n";
                        selesai = true;
                    } else if (pertama) cout << "Stage pertama kali diselesaikan. Energy +3 dan stage tetangga terbuka.\n";
                    else cout << "Farming selesai. Tidak ada bonus energy kemenangan pertama.\n";
                } else if (hasil == STAGE_KALAH) {
                    pemain.posisi = posisiAsal;
                    cout << "Anda kembali ke stage " << posisiAsal << ". Energy tidak dikembalikan.\n";
                } else {
                    pemain.posisi = posisiAsal;
                    cout << "Stage dibatalkan karena input berakhir.\n";
                    selesai = true;
                }
            }
        }
        else if (pilihan == 3) tampilRuteBoss(realm, pemain);
        else if (pilihan == 4) menuUpgrade(pemain);
        else if (pilihan == 5) tampilStatus(pemain);
        else if (pilihan == 6 && pos->tipe == CAMP) pakaiCamp(pemain);
        else cout << "Pilihan tidak valid.\n";

        if (!selesai && cekGameOver(realm, pemain)) {
            cout << "\nGAME OVER: energy tidak cukup untuk aksi yang tersedia dan jatah camp habis.\n";
            selesai = true;
        }
    }
    hapusGraph(realm);
    cout << "Terima kasih telah bermain.\n";
    return 0;
}
