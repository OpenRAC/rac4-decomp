#include "common.h"
#include "names/core.h"

typedef struct {
    u8 f0[0x60];
    s32 f60;
    char f64[0x40][0x50];
    u8 f1464[0x40];
    u8 f14A4;
    s32 f14A8;
    s32 f14AC;
} Type1;

extern char *libc_strncpy(char *, char *, s32);

// Copies up to 0x40 names into the menu object's table, clears their flags and resets the selection.
s32 func_L00_007117F0(Type1 *row, s32 count, char **names) {
    s32 i;

    row->f60 = count;
    if (count > 0x40) {
        row->f60 = 0x40;
    }
    for (i = 0; i < row->f60; i++) {
        if (names[i] != 0) {
            libc_strncpy(row->f64[i], names[i], 0x50);
            row->f64[i][0x4F] = 0;
            row->f1464[i] = 0;
        } else {
            row->f64[i][0] = 0;
            row->f1464[i] = 0;
        }
    }
    if (row->f60 > 0) {
        row->f14A8 = 0;
    } else {
        row->f14A8 = -1;
    }
    row->f14AC = row->f14A8;
    return row->f60;
}
