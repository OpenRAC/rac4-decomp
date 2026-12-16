#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 w0;
    s32 w1;
} Pair;

extern s32 D_00221450;
extern s32 D_00221454;
extern s32 D_00221458;
extern s32 D_0022145C;
extern s32 D_00221460;
extern s32 D_00221464;
extern s32 D_00221468;
extern s32 D_0022146C;

/* Compacts the block pool: moves the blocks of live entries down over freed ones. */
void func_0046F998(void)
{
    s32 i;
    s32 slot;
    s32 last;

    if (D_00221468 < 0x400 - D_00221464 && D_00221460 < D_0022145C) {
        return;
    }
    last = D_0022146C;
    slot = *(u16 *)(last * 8 + D_00221450 + 4);
    for (i = last + 1; i < D_00221464; i++) {
        u8 *entry = (u8 *)(i * 8 + D_00221450);

        if (entry[7] == 0) {
            u8 *obj = *(u8 **)entry;
            u128 *src = *(u128 **)(obj + 0x58);
            s32 n;
            s32 j;

            n = entry[6];
            *(s32 *)(obj + 0x58) = D_00221454 + slot * 64;
            *(u16 *)(i * 8 + D_00221450 + 4) = slot;
            for (j = 0; j < n; j++) {
                u128 *dst = (u128 *)(slot * 64 + D_00221454);

                slot++;
                dst[0] = src[j * 4 + 0];
                dst[1] = src[j * 4 + 1];
                dst[2] = src[j * 4 + 2];
                dst[3] = src[j * 4 + 3];
            }
            ((Pair *)D_00221450)[last++] = ((Pair *)D_00221450)[i];
        }
    }
    D_00221458 = D_00221454 + slot * 64;
    D_0022145C = 0x3094 - slot;
    D_00221464 = last;
    D_0022146C = 0x7FFFFFFF;
    D_00221468 = 0;
    D_00221460 = 0;
}
