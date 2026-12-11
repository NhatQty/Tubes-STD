// game.h - Inti game: Stage Wave, combat elemen, drop, progres pemain
#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "queue.h"

enum HasilStage { STAGE_MENANG, STAGE_KALAH, STAGE_BATAL };
enum HasilLawan { LAWAN_MENANG, LAWAN_KALAH };

// ---- Setup & util ----
void initPlayer(Player &p);
// Baca satu angka dari keyboard. Input yang bukan angka diminta ulang.
// Mengembalikan false jika input habis (EOF), true jika berhasil membaca angka.
bool bacaInt(string prompt, int &hasil);
void tampilStatus(Player p);

// ---- Combat elemen ----
int damageSenjata(Weapon w);                      // damageDasar + 3 x (level-1)
int hitungDamage(Weapon w, Elemen target);        // x1,5 unggul, x0,5 lemah, minimal 1
void tukarSenjata(Player &p);

// ---- Stage Wave (memakai Queue) ----
Monster buatMonsterAcak(int tingkat);             // pilih monster menurut bobot
Monster buatBoss(int tingkat);
void spawnWave(QueueMonster &q, int tingkat, bool adaBoss);
HasilLawan lawanMonsterBerikutnya(Player &p, QueueMonster &q, int tingkat, bool farming);
void tanganiKalah(Player &p, QueueMonster &q);

// Jalankan satu stage penuh sampai wave habis, pemain kalah, atau input berakhir.
//
// Kontrak dengan pemanggil (Realm Map / Graph):
//  - SEBELUM dipanggil: pemanggil sudah memeriksa stage terbuka, level minimum,
//    dan membayar energi (kurangiEnergi). farming = stage tersebut sudah selesai.
//  - STAGE_MENANG: pemanggil menandai stage selesai, memberi hadiah energi +3 dan
//    membuka tetangga hanya pada kemenangan PERTAMA (bukan saat farming).
//    Jika tipe == BOSS, permainan dimenangkan.
//  - STAGE_KALAH: HP sudah dipulihkan ke 30%. Pemanggil mengembalikan p.posisi ke
//    stage asal. Energi yang sudah dibayar tidak dikembalikan.
//  - STAGE_BATAL: input berakhir di tengah stage. Tidak ada hukuman; antrean
//    dikosongkan. Pemanggil sebaiknya keluar dari program.
HasilStage mulaiStageWave(Player &p, int tingkat, TipeStage tipe, bool farming);

// ---- Progres pemain ----
void pulihkanHP(Player &p, int jumlah);
void tambahExp(Player &p, int exp);               // di level maksimum EXP tidak bertambah
void prosesKillMonster(Player &p, int tingkat, bool farming);
bool upgradeSenjata(Player &p, int indeks);

// ---- Energi & camp (hanya mengubah Player; Graph yang memutuskan kapan dipanggil) ----
void tambahEnergi(Player &p, int jumlah);         // tidak melewati energiMaks
bool kurangiEnergi(Player &p, int biaya);         // false (tanpa perubahan) jika energi kurang
bool pakaiCamp(Player &p);                        // pulihkan energi dan HP penuh; false jika jatah habis

#endif
