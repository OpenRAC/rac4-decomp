/* cflags: -mno-split-addresses */
#include "common.h"
s32 D_00221B60 = 0;
extern s32 D_00223C90[];
/* Returns the address of a data block for kind 3 or 15 and writes its size in bytes; returns 0
   for other kinds. */
void *func_L01_00489400(s32 unused, s32 kind, s32 *size) {
    switch (kind) { case 3: *size = 8; return &D_00221B60; case 15: *size = 0x10; return D_00223C90; default: return 0; }
}
