#include "common.h"

/* Set the three float fields of each entry in D_0032C400 (up to D_00222DD4) from its state flags. */
extern s32 D_00222DD4;
extern void *D_0032C400[];

void func_L00_00670668(void) {
    s32 i;
    void **q;
    u8 *t;

    i = 0;
    if (D_00222DD4 > 0) {
        q = D_0032C400;
        do {
            t = (u8 *)*q;
            if (t[0xE] != 0) {
                *(f32 *)(t + 0x10) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x14) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x18) = -1000.0f;
            } else if (t[0xD] != 0) {
                *(f32 *)(t + 0x10) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x14) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x18) = 1000000.0f;
            }
            i++;
            q++;
        } while (i < D_00222DD4);
    }
}
