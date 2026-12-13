#ifndef BINER_H
#define BINER_H

#include "kata.h"

#define NAMA_FILE_BINER "data/hasil.bin"

int simpan_biner(const char nama_file[]);
int muat_biner(const char nama_file[], struct Kelompok data[], int *total);
void bebaskan_data_biner(struct Kelompok data[]);

#endif
