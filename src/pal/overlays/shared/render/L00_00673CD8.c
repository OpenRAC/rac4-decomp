#include "common.h"

extern s32 D_00222DD4;
extern u8 *D_0032C400[];

/* For each tie class, overwrites the three floats at +0x10 when its byte at +0xE or +0xD is set,
   with values that are probably draw distances. */
void func_L00_00673CD8(void) {
    s32 i;

    for (i = 0; i < D_00222DD4; i++) {
        if (D_0032C400[i][0xE] != 0) {
            *(f32 *)(D_0032C400[i] + 0x10) = -1000.0f;
            *(f32 *)(D_0032C400[i] + 0x14) = -1000.0f;
            *(f32 *)(D_0032C400[i] + 0x18) = -1000.0f;
        } else if (D_0032C400[i][0xD] != 0) {
            *(f32 *)(D_0032C400[i] + 0x10) = -1000.0f;
            *(f32 *)(D_0032C400[i] + 0x14) = -1000.0f;
            *(f32 *)(D_0032C400[i] + 0x18) = 1000000.0f;
        }
    }
}
