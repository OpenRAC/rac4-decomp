#include "common.h"

typedef struct {
    s32 f0[20];
    s32 f50;
    u8 pad54[0x10];
} Type1;

typedef struct {
    u8 pad0[0x28];
    Type1 f28[10];
    u8 pad410[0xA0];
    s32 f4B0[10];
} Type2;

extern Type2 D_1E0D78;

/* Accumulates positive row counts and finds the selected value's position in each row. */
void func_L00_0077AE40(s32 *a0, s32 *a1, s32 *a2, s32 *a3) {
    s32 i;
    s32 j;
    s32 none;
    i = 0;
    none = -1;
    do {
        if (D_1E0D78.f4B0[i] != 0 && *a2 == none) {
            *a2 = i;
        }
        if (D_1E0D78.f28[i].f50 > 0) {
            *a0 += D_1E0D78.f28[i].f50;
            *a1 += 1;
        }
        i += 1;
    } while (i < 10);

    i = 0;
    do {
        j = 0;
        while (j < D_1E0D78.f28[i].f50) {
            if (D_1E0D78.f28[i].f0[j] == *a2) {
                *a3 = j;
                break;
            }
            j += 1;
        }
        i += 1;
    } while (i < 10);
}
