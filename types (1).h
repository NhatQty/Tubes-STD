// types.h - Tipe data bentukan & konstanta parameter (Bab 2.5 dan 3.1 laporan)
#ifndef TYPES_H
#define TYPES_H

#include <string>
using namespace std;

// Enumerasi = daftar nama untuk angka: API = 0, AIR = 1, TANAH = 2 (dst.)
enum Elemen { API, AIR, TANAH };
enum TipeStage { BIASA, CAMP, BOSS };

struct Monster {
    string nama;
    Elemen elemen;
    int hp;
    int damage;
    int bobot;      // bobot kemunculan acak (boss = 0)
};

struct Weapon {
    string nama;
    Elemen elemen;
    int damageDasar;
    int level;      // 1..5
};

struct Player {
    int level, exp;
    int hp, hpMaks;
    int energi, energiMaks;
    int campTersisa;
    int material;
    int posisi;         // id stage (dipakai Graph/Realm Map)
    Weapon senjata[2];
    int aktif;          // indeks senjata aktif: 0 atau 1
};

// ---- Fungsi pembantu untuk tipe di atas (isinya ada di types.cpp) ----
Monster buatMonster(string nama, Elemen elemen, int hp, int damage, int bobot);
Weapon buatWeapon(string nama, Elemen elemen, int damageDasar);   // level awal 1
string namaElemen(Elemen e);

// ---- Parameter permainan: satu tempat, mudah di-balance ----
const int HP_AWAL            = 100;
const int ENERGI_AWAL        = 50;
const int LEVEL_MAKS_PLAYER  = 5;
const int EXP_PER_LEVEL      = 30;   // exp untuk naik = 30 x level
const int NAIK_HP_MAKS       = 10;
const int NAIK_ENERGI_MAKS   = 5;
const int WAVE_MIN           = 3;
const int WAVE_MAKS          = 6;
const int HP_PER_TINGKAT     = 5;
const int PCT_HEAL_KILL      = 8;
const int PCT_ORB_CHANCE     = 30;
const int PCT_ORB_HEAL       = 20;
const int MATERIAL_MIN       = 1;
const int MATERIAL_MAKS      = 3;
const int EXP_DASAR_KILL     = 5;
const int EXP_PER_TINGKAT    = 2;
const int LEVEL_MAKS_SENJATA = 5;
const int DMG_PER_LEVEL_SNJ  = 3;
const int BIAYA_UPGRADE_X    = 5;    // 5 x level senjata saat ini
const int PCT_HP_SETELAH_KALAH = 30;

// Bobot kemunculan monster (makin besar, makin sering muncul)
const int BOBOT_GOBLIN = 40;
const int BOBOT_IMP    = 30;
const int BOBOT_SLIME  = 30;
const int BOBOT_OGRE   = 10;
const int BOBOT_DRAKE  = 5;

#endif
