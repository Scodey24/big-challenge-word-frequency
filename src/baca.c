#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "../include/baca.h"
#include "../include/hitung.h"

int dalam_body = 0;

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
            bebaskan_kelompok();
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

int proses_baris(char baris[]) {
    char *awal;
    char *akhir;
    int panjang;
    char *hasil;

    if (dalam_body == 0) {
        awal = strstr(baris, "<body>");

        if (awal == NULL) {
            return 1;
        }

        dalam_body = 1;
        awal = awal + 6;
    } else {
        awal = baris;
    }

    if (dalam_body == 1) {
        akhir = strstr(awal, "</body>");

        if (akhir != NULL) {
            panjang = akhir - awal;
            dalam_body = 0;
        } else {
            panjang = strlen(awal);
        }

        hasil = malloc((panjang + 1) * sizeof(char));

        if (hasil == NULL) {
            printf("Memori untuk teks gagal dialokasikan!\n");
            return 0;
        }

        memcpy(hasil, awal, panjang);
        hasil[panjang] = '\0';

        bersihkan_teks(hasil);

        int status = hitung_frekuensi(hasil);

        free(hasil);

        return status;
    }

    return 1;
}

void bersihkan_teks(char teks[]) {
    int i, j = 0;

    for (i = 0; teks[i] != '\0'; i++) {
        if (isalpha((unsigned char)teks[i])) {
            teks[j] = tolower((unsigned char)teks[i]);
            j++;
        } else {
            teks[j] = ' ';
            j++;
        }
    }

    teks[j] = '\0';
}