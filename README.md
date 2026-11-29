# Big Challenge: Word Frequency (ANSI/C)

Project Big Challenge mata kuliah **SINF-1001 Pemrograman ANSI/C**, Semester Ganjil 2026/2027, Program Studi Informatika, FMIPA, Universitas Syiah Kuala.

Dosen pengasuh: Prof. Dr. Taufik Fuadi Abidin, S.Si., M.Tech dan Fitria Nilamsari, M.Sc

## Anggota Kelompok

| Nama | NPM |
|---|---|
| Almira Carissa Putri | 260810701100041 |
| Syarifah Keisya Kirany | 260810701100056 |

## Deskripsi

Program modular berbahasa C (ANSI/C) yang membaca file teks, mengambil kata-kata di dalam tag `<body>`, menghitung frekuensi kemunculan tiap kata per huruf awal (a sampai z), mengurutkannya, lalu menyimpannya ke file binari.

Aturan pemrosesan:

- Isi tag `<url>...</url>` dan `<title>...</title>` diabaikan.
- Hanya kata di dalam `<body>...</body>` yang diproses.
- Tanda baca dan angka dihapus, semua huruf diubah menjadi huruf kecil.
- Kata dengan panjang kurang dari 4 huruf diabaikan.
- Tokenisasi menggunakan `strtok`.
- Pengurutan menggunakan metode sederhana (bubble, selection, atau insertion sort).

### Aturan Urutan

1. Frekuensi terbesar ke terkecil.
2. Jika frekuensi sama, urut alfabetis (a ke z).

Pengurutan dilakukan **sebelum** data ditulis ke file binari, sehingga data di file binari sudah terurut. Aturan yang sama dipakai untuk menampilkan data dan menentukan peringkat kata.

## Fitur (Menu)

| Pilihan | Fungsi |
|---|---|
| 1 | Simpan hasil ke file binari |
| 2 | Tampilkan maksimum n kata (0 < n <= 20) dengan frekuensi terbesar untuk tiap huruf, dibaca dari file binari, beserta total kata unik |
| 3 | Cari kata: tampilkan huruf, frekuensi, dan peringkat kata di antara kata dengan huruf awal yang sama |
| 4 | Selesai |

Jika pilihan 2 atau 3 dipilih sebelum pilihan 1, program otomatis menyimpan data ke file binari terlebih dahulu, lalu membacanya kembali.

## Format File Binari

```
[total_kata_unik]
[abjad][jumlah_kata]
  [panjang_kata][kata][frekuensi]
  [panjang_kata][kata][frekuensi]
  ...
[abjad][jumlah_kata]
  ...
(berulang sampai abjad z)
```

| Field | Tipe |
|---|---|
| `total_kata_unik` | integer (ditulis sekali di awal) |
| `abjad` | char (a sampai z) |
| `jumlah_kata` | integer |
| `panjang_kata` | integer |
| `kata` | array of char |
| `frekuensi` | integer |

Huruf yang tidak memiliki kata tetap ditulis dengan `jumlah_kata` = 0.

## Struktur Folder

```
.
├── src/         # file sumber (.c)
├── include/     # file header (.h)
├── data/        # file input teks (tidak di-commit jika besar)
├── Makefile
└── README.md
```

> Sesuaikan dengan struktur folder yang sebenarnya.

## Cara Compile dan Menjalankan

Prasyarat: compiler C (misalnya `gcc`) dan `make`.

```bash
# compile
make

# jalankan
./[nama_program]
```

Saat dijalankan, program meminta nama file input:

```
Masukkan nama file input (txt): data/Data-25K.txt
```

Lalu menu akan tampil dan dapat dipilih sesuai kebutuhan.

## Contoh Keluaran (Pilihan 2, n = 3)

```
a {alamak (10), alamat (10), aceh (5)}
b {boikot (20), boliwood (5), bali (3)}
...
z {}
Total kata unik: 3517
```

## Contoh Pencarian (Pilihan 3)

```
aceh: abjad a, frekuensi 5, peringkat ke-3
```

## Pembagian Tugas

| Bagian | Penanggung jawab |
|---|---|
| Baca file, filter tag, pembersihan kata, tokenisasi, frekuensi, sorting | [Nama A] |
| Tulis dan baca file binari, menu, tampil n kata, cari kata | [Nama B] |
| Integrasi, testing, laporan, video | Berdua |

## Referensi

- [Tuliskan sumber yang dipakai, termasuk referensi `strtok`]

## Catatan

- Project ini dikerjakan tanpa Gen-AI untuk penulisan kode program, sesuai ketentuan soal.
- Video presentasi: [link YouTube]
