
#ifndef TYPES_H
#define TYPES_H

#include <string>
using namespace std;

enum Elemen { API, AIR, TANAH };
enum TipeStage { BIASA, CAMP, BOSS };

struct Monster {
    string nama;
    Elemen elemen;
    int hp;
    int damage;
    int bobot;
};

struct Weapon {
    string nama;
    Elemen elemen;
    int damageDasar;
    int level;
};

struct Player {
    int level, exp;
    int hp, hpMaks;
    int energi, energiMaks;
    int campTersisa;
    int material;
    int posisi;
    Weapon senjata[2];
    int aktif;
};

Monster buatMonster(string nama, Elemen elemen, int hp, int damage, int bobot);
Weapon buatWeapon(string nama, Elemen elemen, int damageDasar);
string namaElemen(Elemen e);

const int HP_AWAL = 100;
const int ENERGI_AWAL = 50;
const int LEVEL_MAKS_PLAYER = 5;
const int EXP_PER_LEVEL = 30;
const int NAIK_HP_MAKS = 10;
const int NAIK_ENERGI_MAKS = 5;
const int WAVE_MIN = 3;
const int WAVE_MAKS = 6;
const int HP_PER_TINGKAT = 5;
const int PCT_HEAL_KILL = 8;
const int PCT_ORB_CHANCE = 30;
const int PCT_ORB_HEAL = 20;
const int MATERIAL_MIN = 1;
const int MATERIAL_MAKS = 3;
const int EXP_DASAR_KILL = 5;
const int EXP_PER_TINGKAT = 2;
const int LEVEL_MAKS_SENJATA = 5;
const int DMG_PER_LEVEL_SNJ = 3;
const int BIAYA_UPGRADE_X = 5;
const int PCT_HP_SETELAH_KALAH = 30;

const int BOBOT_GOBLIN = 40;
const int BOBOT_IMP = 30;
const int BOBOT_SLIME = 30;
const int BOBOT_OGRE = 10;
const int BOBOT_DRAKE = 5;

#endif
