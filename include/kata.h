#include <stdio.h>
#ifndef KATA_H
#define KATA_H
#define JUMLAH_HURUF 26

struct Kata {
    int panjang;
    int frekuensi;
    char *teks;
};

struct Kelompok {
    char huruf;
    struct Kata *daftar;
    int jumlah;
    int kapasitas;
};

extern struct Kelompok kelompok[JUMLAH_HURUF];

int baca_file(char nama_file[]);
int proses_baris(char baris[]);
void bersihkan_teks(char teks[]);
int hitung_frekuensi(char teks[]);
int inisialisasi_kelompok(void);
void urutkan_kelompok(void);
void bebaskan_kelompok(void);

#endif