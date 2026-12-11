#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/kata.h"

struct Kelompok kelompok[JUMLAH_HURUF];

int inisialisasi_kelompok(void) {
    int i;

    for (i = 0; i < JUMLAH_HURUF; i++) {
        kelompok[i].huruf = 'a' + i;
        kelompok[i].jumlah = 0;
        kelompok[i].kapasitas = 10;
    kelompok[i].daftar = malloc(kelompok[i].kapasitas * sizeof(struct Kata));

    if (kelompok[i].daftar == NULL) {
    printf("Alokasi memori gagal!\n");

    while (i > 0) {
        i--;
        free(kelompok[i].daftar);
        kelompok[i].daftar = NULL;
    }

    return 0;
}
}
return 1;
}

int hitung_frekuensi(char teks[]) {
    char *kata;
    int indeks;
    int j, ketemu;

    kata = strtok(teks, " \t\n");

    while (kata != NULL) {
        if (strlen(kata) >= 4) {
            indeks = kata[0] - 'a';
            if (indeks < 0 || indeks >= JUMLAH_HURUF) {
    kata = strtok(NULL, " \t\n");
    continue;
}
            ketemu = 0;

            for (j = 0; j < kelompok[indeks].jumlah; j++) {
                if (strcmp(kata, kelompok[indeks].daftar[j].teks) == 0) {
                    kelompok[indeks].daftar[j].frekuensi++;
ketemu = 1;
break;
}
}

if (ketemu == 0) {
    if (kelompok[indeks].jumlah == kelompok[indeks].kapasitas) {
        struct Kata *sementara;

        sementara = realloc(
            kelompok[indeks].daftar,
            kelompok[indeks].kapasitas * 2 * sizeof(struct Kata)
        );

        if (sementara == NULL) {
            printf("Memori gagal diperbesar!\n");
            return 0;
        }

        kelompok[indeks].daftar = sementara;
        kelompok[indeks].kapasitas *= 2;
    }

    kelompok[indeks].daftar[kelompok[indeks].jumlah].teks =
        malloc((strlen(kata) + 1) * sizeof(char));

    if (kelompok[indeks].daftar[kelompok[indeks].jumlah].teks == NULL) {
        printf("Memori untuk kata gagal dialokasikan!\n");
        return 0;
    }

    strcpy(kelompok[indeks].daftar[kelompok[indeks].jumlah].teks, kata);

    kelompok[indeks].daftar[kelompok[indeks].jumlah].panjang = strlen(kata);
    kelompok[indeks].daftar[kelompok[indeks].jumlah].frekuensi = 1;

        kelompok[indeks].jumlah++;
        }
    }

    kata = strtok(NULL, " \t\n");
    }
    return 1;
}

void bebaskan_kelompok(void) {
    int i, j;

    for (i = 0; i < JUMLAH_HURUF; i++) {
        for (j = 0; j < kelompok[i].jumlah; j++) {
            free(kelompok[i].daftar[j].teks);
        }

        free(kelompok[i].daftar);
        kelompok[i].daftar = NULL;
        kelompok[i].jumlah = 0;
        kelompok[i].kapasitas = 0;
    }
}