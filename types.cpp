// types.cpp - Isi fungsi pembantu untuk tipe bentukan di types.h
#include "types.h"

Monster buatMonster(string nama, Elemen elemen, int hp, int damage, int bobot) {
    Monster m;
    m.nama = nama;
    m.elemen = elemen;
    m.hp = hp;
    m.damage = damage;
    m.bobot = bobot;
    return m;
}

Weapon buatWeapon(string nama, Elemen elemen, int damageDasar) {
    Weapon w;
    w.nama = nama;
    w.elemen = elemen;
    w.damageDasar = damageDasar;
    w.level = 1;                       // level awal selalu 1
    return w;
}

string namaElemen(Elemen e) {
    if (e == API) {
        return "Api";
    }
    if (e == AIR) {
        return "Air";
    }
    return "Tanah";
}
