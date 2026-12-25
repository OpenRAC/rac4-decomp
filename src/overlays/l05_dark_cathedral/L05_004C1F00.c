#include "common.h"

s32 D_00221F68 = 0;
s32 D_00221F60 = 0;

/* Returns the spawner's table for a query kind and stores its size: 16 bytes for kind 11, 8
   bytes for kind 20, otherwise 0. From rac3-decomp's func_L04_00313D88. */
void *func_L05_004C1F00(s32 arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 11:
        *size = 16;
        return &D_00221F68;
    case 20:
        *size = 8;
        return &D_00221F60;
    }
    return 0;
}
