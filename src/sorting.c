#include <stdio.h>
#include <string.h>
#include "../include/kata.h"


void urutkan_kelompok(void) {
    int i, j, k;
    struct Kata sementara;

    for (i = 0; i < JUMLAH_HURUF; i++) {
        for (k = 0; k < kelompok[i].jumlah - 1; k++) {
            for (j = 0; j < kelompok[i].jumlah - k - 1; j++) {

                if (kelompok[i].daftar[j].frekuensi <
                    kelompok[i].daftar[j + 1].frekuensi) {

                    sementara = kelompok[i].daftar[j];
                    kelompok[i].daftar[j] = kelompok[i].daftar[j + 1];
                    kelompok[i].daftar[j + 1] = sementara;

                } else if (
                    kelompok[i].daftar[j].frekuensi ==
                    kelompok[i].daftar[j + 1].frekuensi &&
                    strcmp(kelompok[i].daftar[j].teks,
                           kelompok[i].daftar[j + 1].teks) > 0) {

                    sementara = kelompok[i].daftar[j];
                    kelompok[i].daftar[j] = kelompok[i].daftar[j + 1];
                    kelompok[i].daftar[j + 1] = sementara;
                }
            }
        }
    }
}

