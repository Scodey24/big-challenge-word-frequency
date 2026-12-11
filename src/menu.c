#include <stdio.h>
#include <string.h>
#include "menu.h"
#include "biner.h"
#include "tampil.h"

static int baca_angka(void)
{
    char buf[64];
    int x;
    char sisa;

    if (fgets(buf, sizeof(buf), stdin) == NULL) {
        return -1;
    }
    if (sscanf(buf, "%d %c", &x, &sisa) != 1) {
        return -1;
    }
    return x;
}

static void tampilkan_menu(void)
{
    printf("\nPilihan:\n");
    printf("1) Simpan luaran dalam file binari\n");
    printf("2) Tampilkan maksimum n kata untuk tiap abjad\n");
    printf("3) Cari kata\n");
    printf("4) Selesai\n");
    printf("Pilihan anda: ");
}

static int pastikan_tersimpan(int *sudah_simpan)
{
    if (!*sudah_simpan) {
        printf("File biner belum dibuat, menyimpan terlebih dahulu...\n");
        if (!simpan_biner(NAMA_FILE_BINER)) {
            printf("Gagal menyimpan file biner.\n");
            return 0;
        }
        *sudah_simpan = 1;
        printf("Data tersimpan di '%s'.\n", NAMA_FILE_BINER);
    }
    return 1;
}

void jalankan_menu(void)
{
    int pilihan, n, sudah_simpan;
    char kata[256];
    size_t len;

    sudah_simpan = 0;
    pilihan = 0;

    while (pilihan != 4) {
        tampilkan_menu();
        pilihan = baca_angka();

        if (pilihan == 1) {
            if (simpan_biner(NAMA_FILE_BINER)) {
                sudah_simpan = 1;
                printf("Data berhasil disimpan di '%s'.\n", NAMA_FILE_BINER);
            } else {
                printf("Gagal menyimpan file biner.\n");
            }
        } else if (pilihan == 2) {
            if (!pastikan_tersimpan(&sudah_simpan)) {
                continue;
            }
            do {
                printf("Masukkan n (1-20): ");
                n = baca_angka();
                if (n <= 0 || n > 20) {
                    printf("Nilai n harus 1 sampai 20.\n");
                }
            } while (n <= 0 || n > 20);
            tampil_n_kata(NAMA_FILE_BINER, n);
        } else if (pilihan == 3) {
            if (!pastikan_tersimpan(&sudah_simpan)) {
                continue;
            }
            printf("Masukkan kata yang dicari: ");
            if (fgets(kata, sizeof(kata), stdin) == NULL) {
                continue;
            }
            len = strlen(kata);
            if (len > 0 && kata[len - 1] == '\n') {
                kata[len - 1] = '\0';
            }
            cari_kata(NAMA_FILE_BINER, kata);
        } else if (pilihan == 4) {
            printf("Program selesai.\n");
        } else {
            printf("Pilihan tidak valid, masukkan 1 sampai 4.\n");
        }
    }
}
