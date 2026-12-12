// game.cpp - Implementasi inti game (Stage Wave + progres pemain)
#include <iostream>
#include <cstdlib>
#include "game.h"

using namespace std;

// ---------------------------------------------------------------
// Setup & util
// ---------------------------------------------------------------
void initPlayer(Player &p) {
    p.level = 1;
    p.exp = 0;
    p.hp = HP_AWAL;
    p.hpMaks = HP_AWAL;
    p.energi = ENERGI_AWAL;
    p.energiMaks = ENERGI_AWAL;
    p.campTersisa = 1;
    p.material = 0;
    p.posisi = 1;
    p.senjata[0] = buatWeapon("Pedang Api", API, 12);
    p.senjata[1] = buatWeapon("Busur Air", AIR, 10);
    p.aktif = 0;
}

bool bacaInt(string prompt, int &hasil) {
    while (true) {
        cout << prompt;
        cin >> hasil;
        if (!cin.fail()) {
            return true;               // berhasil membaca angka
        }
        if (cin.eof()) {
            return false;              // input sudah habis
        }
        cin.clear();                   // bukan angka: bersihkan status error
        cin.ignore(1000, '\n');        // buang sisa ketikan di baris itu
        cout << "Input harus angka.\n";
    }
}

void tampilStatus(Player p) {
    cout << "Level " << p.level << " (";
    if (p.level >= LEVEL_MAKS_PLAYER) {
        cout << "EXP MAX";
    } else {
        cout << "EXP " << p.exp << "/" << EXP_PER_LEVEL * p.level;
    }
    cout << ") | HP " << p.hp << "/" << p.hpMaks << " | Energy " << p.energi << "/"
         << p.energiMaks << " | Camp " << p.campTersisa << " | Material " << p.material << "\n";
    for (int i = 0; i < 2; i++) {
        if (i == p.aktif) {
            cout << " > ";
        } else {
            cout << "   ";
        }
        cout << p.senjata[i].nama << " [" << namaElemen(p.senjata[i].elemen) << "] Lv "
             << p.senjata[i].level << ", damage " << damageSenjata(p.senjata[i]) << "\n";
    }
}

// ---------------------------------------------------------------
// Combat elemen
// ---------------------------------------------------------------
int damageSenjata(Weapon w) {
    return w.damageDasar + DMG_PER_LEVEL_SNJ * (w.level - 1);
}

// true jika elemen a mengalahkan elemen b: Api > Tanah > Air > Api
bool unggul(Elemen a, Elemen b) {
    if (a == API && b == TANAH) {
        return true;
    }
    if (a == TANAH && b == AIR) {
        return true;
    }
    if (a == AIR && b == API) {
        return true;
    }
    return false;
}

int hitungDamage(Weapon w, Elemen target) {
    int d = damageSenjata(w);
    if (unggul(w.elemen, target)) {
        d = d * 3 / 2;                 // 1,5 kali (bilangan bulat, dibulatkan ke bawah)
    } else if (unggul(target, w.elemen)) {
        d = d / 2;                     // 0,5 kali
    }
    if (d < 1) {
        d = 1;                         // damage minimal 1
    }
    return d;
}

void tukarSenjata(Player &p) {
    if (p.aktif == 0) {
        p.aktif = 1;
    } else {
        p.aktif = 0;
    }
}

// ---------------------------------------------------------------
// Stage Wave
// ---------------------------------------------------------------

// Bobot dipakai sebagai lebar rentang angka acak. Total bobot = 115, sehingga
// angka 0..39 Goblin, 40..69 Imp, 70..99 Slime Air, 100..109 Ogre, 110..114 Fire Drake.
Monster buatMonsterAcak(int tingkat) {
    int total = BOBOT_GOBLIN + BOBOT_IMP + BOBOT_SLIME + BOBOT_OGRE + BOBOT_DRAKE;
    int r = rand() % total;            // angka acak dari 0 sampai total-1
    Monster m;
    if (r < BOBOT_GOBLIN) {
        m = buatMonster("Goblin", TANAH, 30, 5, BOBOT_GOBLIN);
    } else if (r < BOBOT_GOBLIN + BOBOT_IMP) {
        m = buatMonster("Imp", API, 35, 7, BOBOT_IMP);
    } else if (r < BOBOT_GOBLIN + BOBOT_IMP + BOBOT_SLIME) {
        m = buatMonster("Slime Air", AIR, 40, 6, BOBOT_SLIME);
    } else if (r < total - BOBOT_DRAKE) {
        m = buatMonster("Ogre", TANAH, 70, 10, BOBOT_OGRE);
    } else {
        m = buatMonster("Fire Drake", API, 90, 14, BOBOT_DRAKE);
    }
    m.hp = m.hp + HP_PER_TINGKAT * tingkat;
    return m;
}

Monster buatBoss(int tingkat) {
    Monster m = buatMonster("Raja Benteng", API, 150, 16, 0);
    m.hp = m.hp + HP_PER_TINGKAT * tingkat;
    return m;
}

void spawnWave(QueueMonster &q, int tingkat, bool adaBoss) {
    int n = WAVE_MIN + rand() % (WAVE_MAKS - WAVE_MIN + 1);   // 3 sampai 6 monster
    for (int i = 0; i < n; i++) {
        enqueue(q, buatMonsterAcak(tingkat));
    }
    if (adaBoss) {
        enqueue(q, buatBoss(tingkat));  // boss selalu paling belakang
    }
}

HasilLawan lawanMonsterBerikutnya(Player &p, QueueMonster &q, int tingkat, bool farming) {
    Monster m;
    if (!dequeue(q, m)) {
        return LAWAN_MENANG;           // antrean kosong: tidak ada yang dilawan
    }

    Weapon w = p.senjata[p.aktif];
    int dmg = hitungDamage(w, m.elemen);
    string ket;
    if (unggul(w.elemen, m.elemen)) {
        ket = "unggul";
    } else if (unggul(m.elemen, w.elemen)) {
        ket = "lemah";
    } else {
        ket = "netral";
    }
    cout << "Melawan " << m.nama << " [" << namaElemen(m.elemen) << "] dengan "
         << w.nama << " [" << namaElemen(w.elemen) << "] (" << ket
         << ", " << dmg << " dmg/serangan)\n";

    // Bergiliran: pemain menyerang dulu, lalu monster membalas jika masih hidup.
    int hpAwal = p.hp;
    while (m.hp > 0 && p.hp > 0) {
        m.hp = m.hp - dmg;
        if (m.hp > 0) {
            p.hp = p.hp - m.damage;
        }
    }

    if (p.hp <= 0) {
        p.hp = 0;
        cout << m.nama << " mengalahkan kamu. HP " << hpAwal << " -> 0\n";
        return LAWAN_KALAH;
    }
    cout << m.nama << " kalah. Damage diterima " << (hpAwal - p.hp) << ".\n";
    prosesKillMonster(p, tingkat, farming);
    return LAWAN_MENANG;
}

void tanganiKalah(Player &p, QueueMonster &q) {
    kosongkanQueue(q);
    p.hp = p.hpMaks * PCT_HP_SETELAH_KALAH / 100;
    if (p.hp < 1) {
        p.hp = 1;
    }
    cout << "Kamu kalah. Antrean dikosongkan, HP dipulihkan ke " << p.hp
         << "/" << p.hpMaks << ".\n";
}

HasilStage mulaiStageWave(Player &p, int tingkat, TipeStage tipe, bool farming) {
    QueueMonster q;
    initQueue(q);
    bool adaBoss = (tipe == BOSS);
    spawnWave(q, tingkat, adaBoss);
    tampilAntrean(q);

       while (!isEmptyQueue(q)) {
        Monster depan;
        if (peek(q, depan)) {
            Weapon w = p.senjata[p.aktif];
            string ket = "netral";
            if (unggul(w.elemen, depan.elemen)) {
                ket = "unggul";
            } else if (unggul(depan.elemen, w.elemen)) {
                ket = "lemah";
            }
            cout << "\nDepan: " << depan.nama << " [" << namaElemen(depan.elemen)
                 << "] HP " << depan.hp << " DMG " << depan.damage
                 << " | " << w.nama << " (" << ket << ", "
                 << hitungDamage(w, depan.elemen) << " dmg/serangan)\n";
        }
        cout << "\n1. Lawan monster depan  2. Tukar senjata  3. Lihat antrean  4. Status\n";
        int pil;
        if (!bacaInt("Pilihan: ", pil)) {
            kosongkanQueue(q);         // input habis: batalkan tanpa hukuman
            cout << "\nInput berakhir. Stage dibatalkan.\n";
            return STAGE_BATAL;
        }
        if (pil == 1) {
            if (lawanMonsterBerikutnya(p, q, tingkat, farming) == LAWAN_KALAH) {
                tanganiKalah(p, q);
                return STAGE_KALAH;
            }
        } else if (pil == 2) {
            tukarSenjata(p);
            cout << "Senjata aktif: " << p.senjata[p.aktif].nama << "\n";
        } else if (pil == 3) {
            tampilAntrean(q);
        } else if (pil == 4) {
            tampilStatus(p);
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    }
    cout << "\nWave selesai. Stage dimenangkan!\n";
    return STAGE_MENANG;
}

// ---------------------------------------------------------------
// Progres pemain
// ---------------------------------------------------------------
void pulihkanHP(Player &p, int jumlah) {
    p.hp = p.hp + jumlah;
    if (p.hp > p.hpMaks) {
        p.hp = p.hpMaks;
    }
}

void tambahExp(Player &p, int exp) {
    if (p.level >= LEVEL_MAKS_PLAYER) {
        p.exp = 0;                     // level maksimum: EXP tidak dipakai lagi
        return;
    }
    p.exp = p.exp + exp;
    while (p.level < LEVEL_MAKS_PLAYER && p.exp >= EXP_PER_LEVEL * p.level) {
        p.exp = p.exp - EXP_PER_LEVEL * p.level;
        p.level++;
        p.hpMaks = p.hpMaks + NAIK_HP_MAKS;
        p.energiMaks = p.energiMaks + NAIK_ENERGI_MAKS;
        p.hp = p.hpMaks;               // naik level memulihkan HP penuh
        cout << "LEVEL UP! Level " << p.level << " | HP maks " << p.hpMaks
             << " | Energy maks " << p.energiMaks << "\n";
    }
    if (p.level >= LEVEL_MAKS_PLAYER) {
        p.exp = 0;                     // sisa EXP dibuang saat mencapai level maksimum
    }
}

void prosesKillMonster(Player &p, int tingkat, bool farming) {
    int hpSebelum = p.hp;
    pulihkanHP(p, p.hpMaks * PCT_HEAL_KILL / 100);

    bool orb = false;
    if (rand() % 100 < PCT_ORB_CHANCE) {      // peluang 30%
        orb = true;
        pulihkanHP(p, p.hpMaks * PCT_ORB_HEAL / 100);
    }

    int mat = MATERIAL_MIN + rand() % (MATERIAL_MAKS - MATERIAL_MIN + 1);
    p.material = p.material + mat;

    int exp = EXP_DASAR_KILL + EXP_PER_TINGKAT * tingkat;
    if (farming) {
        exp = exp / 2;
    }

    cout << "HP " << hpSebelum << " -> " << p.hp;
    if (orb) {
        cout << " (Health Orb!)";
    }
    cout << ". Material +" << mat;
    if (p.level < LEVEL_MAKS_PLAYER) {
        cout << ", EXP +" << exp;
    }
    cout << "\n";
    tambahExp(p, exp);
}

bool upgradeSenjata(Player &p, int indeks) {
    if (indeks < 0 || indeks > 1) {
        cout << "Senjata tidak valid.\n";
        return false;
    }
    int lv = p.senjata[indeks].level;
    if (lv >= LEVEL_MAKS_SENJATA) {
        cout << p.senjata[indeks].nama << " sudah level maksimum.\n";
        return false;
    }
    int biaya = BIAYA_UPGRADE_X * lv;
    if (p.material < biaya) {
        cout << "Material kurang (" << p.material << "/" << biaya << ").\n";
        return false;
    }
    int damageLama = damageSenjata(p.senjata[indeks]);
    p.material = p.material - biaya;
    p.senjata[indeks].level = lv + 1;
    cout << p.senjata[indeks].nama << " naik ke Lv " << p.senjata[indeks].level
         << ". Damage " << damageLama << " -> " << damageSenjata(p.senjata[indeks])
         << ". Material tersisa: " << p.material << "\n";
    return true;
}

// ---------------------------------------------------------------
// Energi & camp
// ---------------------------------------------------------------
void tambahEnergi(Player &p, int jumlah) {
    p.energi = p.energi + jumlah;
    if (p.energi > p.energiMaks) {
        p.energi = p.energiMaks;
    }
}

bool kurangiEnergi(Player &p, int biaya) {
    if (biaya > p.energi) {
        return false;
    }
    p.energi = p.energi - biaya;
    return true;
}

bool pakaiCamp(Player &p) {
    if (p.campTersisa <= 0) {
        cout << "Jatah camp sudah habis.\n";
        return false;
    }
    p.campTersisa--;
    p.energi = p.energiMaks;
    p.hp = p.hpMaks;
    cout << "Camp dipakai. HP dan energy pulih penuh. Sisa camp: " << p.campTersisa << "\n";
    return true;
}
