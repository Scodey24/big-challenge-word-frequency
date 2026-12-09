
#include <stdio.h>
#include <stdlib.h>
#include "../include/kata.h"

int baca_file(char nama_file[]) {
    FILE *file;
    char *baris;
    int kapasitas = 1000;
    int panjang = 0;
    int karakter;

    file = fopen(nama_file, "r");

    if (file == NULL) {
        printf("File gagal dibuka!\n");
        return 0;
    }

    baris = malloc(kapasitas * sizeof(char));

    if (baris == NULL) {
        fclose(file);
        return 0;
    }

    if (inisialisasi_kelompok() == 0) {
        free(baris);
        fclose(file);
        return 0;
    }

    while ((karakter = fgetc(file)) != EOF) {
        if (karakter == '\n') {
            baris[panjang] = '\0';

if (proses_baris(baris) == 0) {
    free(baris);
    fclose(file);
    bebaskan_kelompok();
    return 0;
}

panjang = 0;
        } else {
            if (panjang + 1 >= kapasitas) {
                kapasitas *= 2;
                char *sementara = realloc(baris, kapasitas);

                if (sementara == NULL) {
    free(baris);
    fclose(file);
    bebaskan_kelompok();
    return 0;
}

                baris = sementara;
            }

            baris[panjang] = karakter;
            panjang++;
        }
    }

    if (panjang > 0) {
    baris[panjang] = '\0';

    if (proses_baris(baris) == 0) {
        free(baris);
        fclose(file);
        return 0;
    }
}
if (ferror(file)) {
    printf("Terjadi kesalahan saat membaca file!\n");
    free(baris);
    fclose(file);
    bebaskan_kelompok();
    return 0;
}

    free(baris);
    fclose(file);

    return 1;
}
