/* Not matching yet: SIZE ours 608 / disc 604 (tools/try_func.py func_0045CC28 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    char _p0[0x10];
    s32 f10;
    s32 f14;
} Unk172160;

typedef struct {
    char _p0[0x104];
    u8 f104[10];
} Unk21DFE8;

extern Unk172160 D_00172160;
extern Unk21DFE8 *D_0021DFE8;
extern s32 D_00171D50[9][4];
extern s32 D_001DFAB0[9][8];
extern s32 D_001DFBE0[];
extern u8 D_001711D0[][4];
extern u8 D_00171DEC[];
extern u8 D_001DFBD0[];
extern u8 D_001DFBD8[];

/* Copies each local player's saved settings into the slot of its controller, with the byte that belongs to the player's place in the game. */
void func_0045CC28(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 slot;
    s32 k;

    for (i = 0; i < D_00172160.f14; i++) {
        n = -1;
        for (j = 0; j < 10; j++) {
            if (D_0021DFE8->f104[j] == D_00172160.f10) {
                n++;
                if (n == i) {
                    slot = j;
                    break;
                }
            }
        }
        k = D_001DFBE0[i];
        if (k != -1) {
            D_001DFAB0[0][k] = D_00171D50[0][i];
            D_001DFAB0[1][k] = D_00171D50[1][i];
            D_001DFAB0[2][k] = D_00171D50[2][i];
            D_001DFAB0[3][k] = D_00171D50[3][i];
            D_001DFAB0[4][k] = D_00171D50[4][i];
            D_001DFAB0[5][k] = D_00171D50[5][i];
            D_001DFAB0[6][k] = D_00171D50[6][i];
            D_001DFAB0[7][k] = D_00171D50[7][i];
            D_001DFAB0[8][k] = D_00171D50[8][i];
            D_001DFBD0[k] = D_001711D0[slot][0];
            D_001DFBD8[k] = D_00171DEC[k];
        }
    }
}
