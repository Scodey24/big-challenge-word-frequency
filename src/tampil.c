#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "tampil.h"
#include "biner.h"

void tampil_n_kata(const char nama_file[], int n)
{
    struct Kelompok data[JUMLAH_HURUF];
    int total, i, j, batas;

    if (!muat_biner(nama_file, data, &total)) {
        printf("Gagal membaca file biner '%s'.\n", nama_file);
        return;
    }

    for (i = 0; i < JUMLAH_HURUF; i++) {
        printf("%c\t{", data[i].huruf);

        batas = (data[i].jumlah < n) ? data[i].jumlah : n;
        for (j = 0; j < batas; j++) {
            if (j > 0) {
                printf(", ");
            }
            printf("%s (%d)", data[i].daftar[j].teks, data[i].daftar[j].frekuensi);
        }
        printf("}\n");
    }
    printf("Total kata unik: %d\n", total);

    bebaskan_data_biner(data);
}

void cari_kata(const char nama_file[], const char kata[])
{
    struct Kelompok data[JUMLAH_HURUF];
    char cari[256];
    int total, i, idx, ketemu;
    size_t len;

    len = strlen(kata);
    if (len == 0 || len >= sizeof(cari)) {
        printf("Kata tidak valid.\n");
        return;
    }
    for (i = 0; i < (int)len; i++) {
        cari[i] = (char)tolower((unsigned char)kata[i]);
    }
    cari[len] = '\0';

    if (cari[0] < 'a' || cari[0] > 'z') {
        printf("Kata '%s' tidak ada.\n", cari);
        return;
    }
    idx = cari[0] - 'a';

    if (!muat_biner(nama_file, data, &total)) {
        printf("Gagal membaca file biner '%s'.\n", nama_file);
        return;
    }

    ketemu = 0;
    for (i = 0; i < data[idx].jumlah; i++) {
        if (strcmp(data[idx].daftar[i].teks, cari) == 0) {
            printf("%s: abjad %c, frekuensi %d, peringkat ke-%d\n",
                   cari, data[idx].huruf, data[idx].daftar[i].frekuensi, i + 1);
            ketemu = 1;
            break;
        }
    }
    if (!ketemu) {
        printf("Kata '%s' tidak ada.\n", cari);
    }

    bebaskan_data_biner(data);
}
