#include <stdio.h>
#include <stdlib.h>
#include "biner.h"

int simpan_biner(const char nama_file[])
{
    FILE *f;
    int i, j, total;
    char huruf;
    struct Kata *k;

    f = fopen(nama_file, "wb");
    if (f == NULL) {
        return 0;
    }

    total = 0;
    for (i = 0; i < JUMLAH_HURUF; i++) {
        total += kelompok[i].jumlah;
    }

    fwrite(&total, sizeof(int), 1, f);

    for (i = 0; i < JUMLAH_HURUF; i++) {
        huruf = (char)('a' + i);
        fwrite(&huruf, sizeof(char), 1, f);
        fwrite(&kelompok[i].jumlah, sizeof(int), 1, f);

        for (j = 0; j < kelompok[i].jumlah; j++) {
            k = &kelompok[i].daftar[j];
            fwrite(&k->panjang, sizeof(int), 1, f);
            /* tulis ISI kata, bukan alamat pointer teks */
            fwrite(k->teks, sizeof(char), k->panjang, f);
            fwrite(&k->frekuensi, sizeof(int), 1, f);
        }
    }

    fclose(f);
    return 1;
}

void bebaskan_data_biner(struct Kelompok data[])
{
    int i, j;

    for (i = 0; i < JUMLAH_HURUF; i++) {
        for (j = 0; j < data[i].jumlah; j++) {
            free(data[i].daftar[j].teks);
        }
        free(data[i].daftar);
        data[i].daftar = NULL;
        data[i].jumlah = 0;
        data[i].kapasitas = 0;
    }
}

int muat_biner(const char nama_file[], struct Kelompok data[], int *total)
{
    FILE *f;
    int i, j, ok;
    int jumlah, panjang, frekuensi;
    char huruf;
    char *teks;
    struct Kata *k;

    f = fopen(nama_file, "rb");
    if (f == NULL) {
        return 0;
    }

    for (i = 0; i < JUMLAH_HURUF; i++) {
        data[i].huruf = (char)('a' + i);
        data[i].daftar = NULL;
        data[i].jumlah = 0;
        data[i].kapasitas = 0;
    }

    ok = 1;
    if (fread(total, sizeof(int), 1, f) != 1) {
        ok = 0;
    }

    for (i = 0; i < JUMLAH_HURUF && ok; i++) {
        if (fread(&huruf, sizeof(char), 1, f) != 1 ||
            fread(&jumlah, sizeof(int), 1, f) != 1 ||
            jumlah < 0) {
            ok = 0;
            break;
        }
        data[i].huruf = huruf;

        if (jumlah > 0) {
            data[i].daftar = (struct Kata *)malloc(jumlah * sizeof(struct Kata));
            if (data[i].daftar == NULL) {
                ok = 0;
                break;
            }
            data[i].kapasitas = jumlah;
        }

        for (j = 0; j < jumlah; j++) {
            if (fread(&panjang, sizeof(int), 1, f) != 1 || panjang <= 0) {
                ok = 0;
                break;
            }
            teks = (char *)malloc(panjang + 1);
            if (teks == NULL) {
                ok = 0;
                break;
            }
            if (fread(teks, sizeof(char), panjang, f) != (size_t)panjang ||
                fread(&frekuensi, sizeof(int), 1, f) != 1) {
                free(teks);
                ok = 0;
                break;
            }
            teks[panjang] = '\0';

            k = &data[i].daftar[j];
            k->panjang = panjang;
            k->frekuensi = frekuensi;
            k->teks = teks;
            data[i].jumlah++;
        }
    }

    fclose(f);

    if (!ok) {
        bebaskan_data_biner(data);
        return 0;
    }
    return 1;
}
