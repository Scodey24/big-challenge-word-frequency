#include <stdio.h>
#include <string.h>
#include "kata.h"
#include "sorting.h"
#include "menu.h"
#include "hitung.h"
#include "baca.h"

int main(void)
{
    char nama_file[256];
    size_t len;

    printf("Masukkan nama file input (txt): ");
    if (fgets(nama_file, sizeof(nama_file), stdin) == NULL) {
        printf("Input tidak terbaca.\n");
        return 1;
    }

    len = strlen(nama_file);
    if (len > 0 && nama_file[len - 1] == '\n') {
        nama_file[len - 1] = '\0';
    }

    if (baca_file(nama_file) == 0) {
        printf("Pemrosesan file gagal. Program berhenti.\n");
        return 1;
    }

    urutkan_kelompok();

    jalankan_menu();

    bebaskan_kelompok();

    return 0;
}
