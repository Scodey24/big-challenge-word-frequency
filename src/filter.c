#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/kata.h"

int dalam_body = 0;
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
