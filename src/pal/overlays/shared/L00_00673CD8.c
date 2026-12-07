#include "common.h"

extern s32 D_00222DD4;
extern u8 *D_0032C400[];

/* Sets the vector at 0x10 of each table entry to (-1000,-1000,-1000) if byte 0xE is set, else to (-1000,-1000,1e6) if byte 0xD is set. */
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
