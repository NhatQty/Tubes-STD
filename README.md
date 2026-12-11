# Tubes-STD
Dungeon Realm: Valenthia
Proyek Tugas Besar Struktur Data berupa game console C++ yang mengadaptasi dua mekanik dari Dungeon Hunter 5: Realm Map untuk navigasi stage dan Stage Wave untuk pertarungan monster.
Fitur
- Peta realm dengan lima stage: Gerbang Valenthia, Hutan Gelap, Gua Api, Kamp Pemburu, dan Benteng Raja.
- Navigasi hanya ke stage yang terbuka dan bertetangga, atau masuk ulang ke stage saat ini.
- Biaya perjalanan menghitung biaya jalur ditambah biaya masuk stage. Stage yang sudah selesai dapat diulang dengan biaya masuk separuh.
- Pencarian rute termurah menuju Boss menggunakan Dijkstra.
- Stage Wave dengan 3–6 monster acak; stage Boss menambahkan boss di akhir antrean.
- Queue FIFO berbasis linked list dengan head dan tail.
- Sistem elemen Api, Air, dan Tanah; dua senjata; pertukaran senjata; damage elemen.
- HP, energy, EXP, level pemain, material, Health Orb, dan upgrade senjata.
- Camp satu kali untuk memulihkan HP dan energy penuh.
- Kondisi menang setelah Boss dikalahkan dan Game Over saat tidak ada aksi yang dapat dibayar.
Struktur data
Graph berbobot (Realm Map)
Graph disimpan sebagai adjacency list menggunakan linked list buatan sendiri. Stage adalah vertex dan Edge adalah jalur dua arah berbobot. Bobot perjalanan memperhitungkan biaya jalan dan biaya masuk efektif stage tujuan.
Queue (Stage Wave)
Queue menggunakan linked list dengan pointer head, tail, dan penghitung jumlah. Monster dimasukkan dari belakang (enqueue) dan dilawan dari depan (dequeue), mengikuti FIFO.

Tidak menggunakan std::vector, std::queue, atau container struktur data siap pakai.
Struktur folder
.
├── main.cpp       # integrasi menu dan alur permainan
├── types.h        # enum, struct, dan konstanta permainan
├── types.cpp      # fungsi pembantu tipe bentukan
├── graph.h        # deklarasi ADT Graph
├── graph.cpp      # implementasi Graph, Dijkstra, navigasi
├── queue.h        # deklarasi ADT Queue
├── queue.cpp      # implementasi Queue linked list
├── game.h         # deklarasi mekanik combat dan progres
├── game.cpp       # implementasi combat, wave, drop, progres
└── README.md
Cara menjalankan
Persyaratan: compiler C++ yang mendukung C++11 atau lebih baru (contoh: g++/MinGW).
Linux / macOS / WSL
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp game.cpp graph.cpp queue.cpp types.cpp -o dungeon_realm
./dungeon_realm
Windows (MinGW)
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp game.cpp graph.cpp queue.cpp types.cpp -o dungeon_realm.exe
./dungeon_realm.exe
Alur singkat permainan
1. Pemain mulai di Stage 1 dengan HP 100, energy 50, level 1, dan dua senjata.
2. Lihat peta dan pilih stage yang terbuka serta terhubung dengan posisi saat ini.
3. Program memeriksa level minimum dan energy, lalu mengurangi biaya perjalanan.
4. Stage biasa/Boss menjalankan antrean monster. Pemain dapat melawan, menukar senjata, melihat antrean, atau melihat status.
5. Kemenangan pertama membuka stage tetangga dan memberi energy +3. Farming memberi EXP separuh dan tidak memberi bonus energy kemenangan pertama.
6. Stage Camp tidak memiliki wave dan menyediakan satu kali pemulihan HP serta energy penuh.
7. Kalah mengembalikan pemain ke stage asal, tidak mengembalikan energy, dan memulihkan HP ke 30% maksimum.
8. Kalahkan Boss untuk menyelesaikan permainan.
Anggota kelompok
- Muhammad Nihat Ulil Amri – 103052500020
- Rasyid Farhan Firdaus – 103052500025
- Ale Wakis Melandri – 103052500031

Referensi
- Instruksi Tugas Besar Struktur Data Semester Ganjil 2026/2027.
- Dungeon Hunter 5 Wiki. (n.d.). FAQ. https://dungeonhunter5.fandom.com/wiki/FAQ
- Dungeon Hunter 5 Wiki. (n.d.). Stronghold. https://dungeonhunter5.fandom.com/wiki/Stronghold
- Gameloft. (n.d.). Dungeon Hunter 5: Action RPG [Aplikasi]. Google Play. https://play.google.com/store/apps/details?id=com.gameloft.android.ANMP.Gloft5DHM
- Gameloft. (2015, June 23). Dungeon Hunter 5 – Sworn Blades [Video]. YouTube. https://www.youtube.com/watch?v=YYZ-g27-_no
- MMOHuts. (n.d.). Dungeon Hunter 5.
- TouchArcade. (n.d.). Dungeon Hunter 5 Review.
- Windows Central. (n.d.). First impressions of Dungeon Hunter 5.
- Android Central. (n.d.). Dungeon Hunter 5 slashes its way to Android devices.
