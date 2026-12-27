#ifndef GAME_H
#define GAME_H

#include "types.h"
#include "queue.h"

enum HasilStage { STAGE_MENANG, STAGE_KALAH, STAGE_BATAL };
enum HasilLawan { LAWAN_MENANG, LAWAN_KALAH };

void initPlayer(Player &p);
bool bacaInt(string prompt, int &hasil);
void tampilStatus(Player p);

int damageSenjata(Weapon w);
int hitungDamage(Weapon w, Elemen target);
void tukarSenjata(Player &p);

Monster buatMonsterAcak(int tingkat);
Monster buatBoss(int tingkat);
void spawnWave(QueueMonster &q, int tingkat, bool adaBoss);
HasilLawan lawanMonsterBerikutnya(Player &p, QueueMonster &q, int tingkat, bool farming);
void tanganiKalah(Player &p, QueueMonster &q);

HasilStage mulaiStageWave(Player &p, int tingkat, TipeStage tipe, bool farming);

void pulihkanHP(Player &p, int jumlah);
void tambahExp(Player &p, int exp);
void prosesKillMonster(Player &p, int tingkat, bool farming);
bool upgradeSenjata(Player &p, int indeks);

void tambahEnergi(Player &p, int jumlah);
bool kurangiEnergi(Player &p, int biaya);
bool pakaiCamp(Player &p);

#endif
