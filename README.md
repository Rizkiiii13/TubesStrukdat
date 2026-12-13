# Monster Hunter: Console Guild

Aplikasi console C++ yang mereplikasi mekanik game *Monster Hunter: World* menggunakan struktur data linked list yang dibuat sendiri (tanpa `vector`, `list`, `map`, atau container STL lain). Dibuat untuk Tugas Besar Struktur Data, Semester Ganjil 2026/2027, S1 Sains Data, Universitas Telkom.

## Anggota Kelompok

| Nama | NIM |
|---|---|
| Ryan Azrya Altriyananda | 103052500098 |
| Muhammad Rizki Rasyah | 103052500029 |

## Mekanik dan Struktur Data

| Mekanik | Struktur Data | Jenis | File |
|---|---|---|---|
| Area, Monster, dan Part (areaMLL) | Multi Linked List 3 tingkat (Area → Monster → Part) | Nonlinier | `AreaMLL`, `AreaMechanics`, `MonsterMechanics` |
| Quest Board | Singly Linked List | Linier | `QuestSLL`, `QuestMechanics` |
| Inventori Material | Singly Linked List | Linier | `MaterialSLL` |
| Alur perburuan (Hunt) | Menghubungkan ketiga struktur di atas | - | `HuntSystem` |

Quest menargetkan monster pada areaMLL melalui `targetMonsterId`, sedangkan material dari part break dan carving disimpan pada inventori.

## Struktur Berkas

```
MonsterHunter/
├── main.cpp              Menu utama, inisialisasi data, dan dealokasi memori
├── AreaMLL.h/.cpp        Tipe AreaList, AreaNode, AreaMonster, PartNode + primitive areaMLL
├── AreaMechanics.h/.cpp  seedAreas dan menuAreas
├── MonsterMechanics.h/.cpp  breakPart dan carveReward
├── QuestSLL.h/.cpp       Tipe QuestList, Quest + primitive Quest Board, seedQuests
├── QuestMechanics.h/.cpp acceptQuest, completeQuest, menuQuests
├── MaterialSLL.h/.cpp    Tipe MaterialList, MaterialNode + primitive inventori
├── HuntSystem.h/.cpp     runHunt (perburuan turn-based)
└── MonsterHunter.cbp     Berkas proyek Code::Blocks
```

## Menu Program

```
=== MONSTER HUNTER: CONSOLE GUILD ===
Hunter: Guild Hunter | Zenny: 0
1. Lihat Arena dan Monster
2. Lihat Quest Board
3. Mulai Hunt
4. Lihat Inventori Material
0. Keluar
```

1. **Lihat Arena dan Monster**: menampilkan hierarki arena, monster (HP, ATK), dan part (HP, penanda `[BROKEN]`).
2. **Lihat Quest Board**: menampilkan quest beserta star rank, monster target, arena, reward zenny, dan penanda `[ACTIVE]`.
3. **Mulai Hunt**: tampilkan daftar quest dan pilih ID quest (`0` untuk batal), lalu bertarung secara turn-based.
4. **Lihat Inventori Material**: menampilkan material yang terkumpul beserta jumlahnya.
0. **Keluar**: mengakhiri program dan membebaskan seluruh memori.

## Data Awal

Data dimasukkan otomatis saat program dimulai (`seedAreas` dan `seedQuests`).

| Arena | Monster | Part |
|---|---|---|
| Ancient Forest | Rathalos | Head, Tail, Wings |
| Wildspire Waste | Barroth | Head, Forelimbs |
| Coral Highlands | Tzitzi-Ya-Ku | Pulse Organs, Claws |
| Rotten Vale | Great Girros | Head, Forelimbs |
| Elder's Recess | Dodogama | Head, Forelimbs |

| ID | Quest | Star | Target | Reward |
|---:|---|---:|---|---:|
| 1 | A Fiery Throne Atop the Forest | 5 | Rathalos | 5.400z |
| 2 | Rathalos Rematch | 7 | Rathalos | 12.600z |
| 3 | Mired in the Spire | 3 | Barroth | 2.520z |
| 4 | A Crown of Mud and Anger | 6 | Barroth | 7.200z |
| 5 | A Tzitzi for Science | 4 | Tzitzi-Ya-Ku | 3.240z |
| 6 | A Rotten Thing To Do | 4 | Great Girros | 3.240z |
| 7 | Dodogama Drama | 6 | Dodogama | 9.000z |

## Aturan Perburuan

- Hanya satu quest yang boleh aktif pada satu waktu. HP monster dan part dipulihkan saat quest baru diterima.
- Setiap giliran, pemain memilih:
  - **Serang monster**: HP monster berkurang 30.
  - **Serang part**: part menerima 25 damage dan HP monster berkurang 18. Part yang HP-nya habis menjadi `[BROKEN]` dan material part langsung masuk inventori. Part yang sudah patah tidak dapat diserang lagi.
  - **Mundur**: membatalkan quest aktif tanpa reward, lalu daftar quest ditampilkan lagi untuk memilih quest lain (`0` untuk kembali ke menu utama). HP monster tidak dipulihkan sampai quest untuk monster itu diterima lagi.
- Setelah pemain menyerang (atau memilih aksi yang tidak valid) dan monster masih hidup, monster membalas sebesar nilai ATK-nya. Saat mundur, monster tidak membalas. HP hunter awal adalah 250.
- **Menang** (HP monster habis): zenny bertambah sebesar reward quest ditambah reward carve (`20 + 35 × jumlah part broken`), dan 1 material carve monster masuk inventori.
- **Kalah** (HP hunter habis): quest gagal tanpa reward.

## Cara Menjalankan

Persyaratan: compiler C++ dengan dukungan C++11 atau lebih baru (misalnya g++).

**Terminal**, dari dalam folder `MonsterHunter`:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp AreaMLL.cpp AreaMechanics.cpp MonsterMechanics.cpp QuestSLL.cpp QuestMechanics.cpp MaterialSLL.cpp HuntSystem.cpp -o MonsterHunter
./MonsterHunter          # Windows: MonsterHunter.exe
```

**Code::Blocks**: buka `MonsterHunter.cbp` (sudah memuat seluruh berkas `.cpp` dan `.h`), lalu pilih *Build and Run*.

## Catatan

- Nilai HP, damage, dan hadiah carve adalah angka simulasi sederhana, bukan rumus asli *Monster Hunter: World*.
- Material part dan carve diberikan pasti (tidak ada peluang drop seperti di game aslinya).
- Data hanya disimpan selama program berjalan (tidak ada penyimpanan ke berkas).
- Input bukan angka pada menu utama dan saat hunt ditangani dengan `cin.clear()` dan `cin.ignore()`. Menu utama menampilkan "Masukkan angka.", sedangkan aksi hunt yang tidak valid tetap menghabiskan satu giliran.
- Menu tambah/hapus data belum tersedia. Fungsi `insertArea`, `insertMonsterToArea`, `insertPart`, dan `insertQuest` hanya dipakai untuk mengisi data awal, sedangkan `deleteMonsterFromArea` dan `deleteQuest` belum dipanggil di mana pun.

## Referensi

- Capcom. 2018. *Monster Hunter: World*.
- [Daftar quest Monster Hunter: World](https://mhworld.kiranico.com/en/quests) (acuan nama quest, target, dan reward zenny).
