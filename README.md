# Big Challenge: Word Frequency (ANSI/C)

Program berbahasa C untuk menghitung frekuensi kata dari file teks bertag, mengurutkannya per huruf awal, menyimpannya ke **file biner**, 
lalu menampilkan dan mencari datanya langsung dari file biner tersebut.

Project Big Challenge, mata kuliah **SINF-1001 Pemrograman ANSI/C**, Semester Ganjil 2026/2027, Program Studi Informatika, FMIPA, Universitas Syiah Kuala.

Dosen pengasuh: Prof. Dr. Taufik Fuadi Abidin, S.Si., M.Tech dan Fitria Nilamsari, M.Sc

## Tim

| Anggota | NPM | Bagian |
|---|---|---|
| Almira Carissa Putri | 260810701100041 | Baca file, pembersihan, hitung frekuensi, sorting |
| Syarifah Keisya Kirany | 260810701100056 | File biner, menu, tampil n kata, cari kata |

## Fitur

- Membaca file teks besar (diuji dengan `Data-25K.txt`, 25 ribu baris) dan hanya memproses isi `<body>...</body>`. Isi `<url>` dan `<title>` diabaikan.
- Pembersihan kata: tanda baca dan angka dibuang, semua huruf menjadi huruf kecil, kata kurang dari 4 huruf diabaikan.
- Tokenisasi dengan `strtok`, penyimpanan dengan `array` dan `struct` yang tumbuh dinamis (`malloc`/`realloc`).
- Pengurutan per huruf awal (a sampai z): **frekuensi terbesar dulu, jika sama urut alfabetis**.
- Penyimpanan ke file biner (`data/hasil.bin`) dengan format sesuai soal.
- Menu interaktif: simpan biner, tampil n kata teratas per huruf, dan cari kata beserta peringkatnya.
- Jika menu 2 atau 3 dipilih sebelum menu 1, program otomatis menyimpan file biner terlebih dahulu.

## Struktur Proyek

```
.
├── include/
│   ├── kata.h        # struct Kata, struct Kelompok, deklarasi global
│   ├── baca.h        # baca file, filter tag, pembersihan teks
│   ├── hitung.h      # inisialisasi dan penghitungan frekuensi
│   ├── sorting.h     # pengurutan per kelompok huruf
│   ├── biner.h       # tulis dan baca file biner
│   ├── tampil.h      # tampil n kata dan cari kata
│   └── menu.h        # menu utama
├── src/
│   ├── baca.c
│   ├── hitung.c
│   ├── sorting.c
│   ├── biner.c
│   ├── tampil.c
│   ├── menu.c
│   └── main.c        # menggabungkan semua modul
├── data/
│   └── Data-25K.txt  # file input uji
├── Makefile
├── .gitignore
└── README.md
```

## Cara Build dan Menjalankan

Prasyarat: `gcc` dan `make`. Jalankan semua perintah dari **folder utama proyek**.

```bash
make          # compile, menghasilkan file "program"
make run      # compile (jika perlu) lalu langsung jalankan
make clean    # hapus build/, program, dan data/hasil.bin
```

Atau compile manual:

```bash
gcc -std=c99 -Wall -Wextra -pedantic -Iinclude src/*.c -o program
./program
```

## Cara Pakai

1. Jalankan program, lalu masukkan nama file input beserta foldernya:

```
Masukkan nama file input (txt): data/Data-25K.txt
```

2. Program membaca, membersihkan, menghitung, dan mengurutkan data.
3. Pilih menu:

| Pilihan | Fungsi |
|---|---|
| 1 | Simpan hasil ke file biner (`data/hasil.bin`) |
| 2 | Masukkan n (1 sampai 20), tampilkan n kata teratas per huruf beserta total kata unik |
| 3 | Cari kata, tampilkan abjad, frekuensi, dan peringkat |
| 4 | Selesai |

### Contoh Keluaran (menu 2, n = 1, `Data-25K.txt`, cuplikan)

```
h	{harus (16151)}
i	{indonesia (13236)}
...
y	{yang (108621)}
z	{zimbio (2231)}
Total kata unik: 64216
```

### Contoh Pencarian (menu 3)

```
yang: abjad y, frekuensi 108621, peringkat ke-1
```

Jika kata tidak ditemukan, program menampilkan pesan bahwa kata tersebut tidak ada.

## Alur Program

```
Input nama file
      |
      v
baca_file()          baca per baris, ambil isi <body> saja
      |
      v
bersihkan_teks()     buang tanda baca dan angka, huruf kecil
      |
      v
hitung_frekuensi()   strtok, buang kata < 4 huruf, hitung per huruf awal
      |
      v
urutkan_kelompok()   frekuensi menurun, lalu alfabetis
      |
      v
jalankan_menu()      simpan biner / tampil n kata / cari kata
```

Data diurutkan **sebelum** ditulis ke file biner, sehingga isi file sudah terurut. Menu 2 cukup mengambil n kata pertama dari tiap huruf, dan peringkat pada menu 3 sama dengan posisi kata di file.

## Format File Biner

```
[total_kata_unik]
[abjad][jumlah_kata]
  [panjang_kata][kata][frekuensi]
  [panjang_kata][kata][frekuensi]
  ...
(diulang untuk abjad a sampai z)
```

| Field | Tipe | Keterangan |
|---|---|---|
| `total_kata_unik` | int | Header, ditulis sekali di awal |
| `abjad` | char | `a` sampai `z` |
| `jumlah_kata` | int | Jumlah kata pada abjad tersebut (0 jika kosong) |
| `panjang_kata` | int | Panjang kata |
| `kata` | array of char | Isi kata (tanpa karakter null) |
| `frekuensi` | int | Jumlah kemunculan |

Saat dibaca kembali, tiap kata diberi karakter null di akhir.

## Aturan Urutan (dikonfirmasi dosen)

1. Frekuensi terbesar ke terkecil.
2. Jika frekuensi sama, alfabetis (misalnya `aceh` sebelum `alamat`).
3. Aturan yang sama dipakai untuk peringkat pada pencarian kata.

## Hasil Pengujian

| Skenario | Hasil |
|---|---|
| File kecil buatan sendiri (tag, tanda baca, angka, kata pendek) | Sesuai: isi `<url>` dan `<title>` diabaikan, tanda baca dan angka dibuang, kata kurang dari 4 huruf tidak masuk, urutan benar |
| `Data-25K.txt`: total kata unik | 64216 |
| `Data-25K.txt`: ukuran file biner | sekitar 1003 KB |
| `Data-25K.txt`: waktu proses | 3 detik |
| Input n tidak valid (0, 21, huruf) | Ditolak dan diminta ulang |
| Menu 2 atau 3 sebelum menu 1 | Menyimpan biner otomatis |
| Kata tidak ditemukan | Pesan "tidak ada" |

## Catatan

- Video presentasi: []
- Laporan lengkap: [\[LAPORAN PENYELESAIAN PROJECT BIG CHALLENGE\]](https://docs.google.com/document/d/1aF5_FOO-ZZVwD0iY01EClZ5Ju1-i7QYDu8qZ1FfmcdA/edit?usp=sharing)