#include "common.h"
#include "names/core.h"

extern u8 D_004C1610[];
extern void libc_sprintf(u8 *, u8 *, s32, s32, s32);

/* Formats the entry's file name from its three key numbers into path. */
void func_L00_00775200(s32 *entry, u8 *path) {
    libc_sprintf(path, D_004C1610, entry[1], entry[2], entry[3]);
}
