/* cflags: @ee29 -O2 -G8 */
/* Donor: src/overlays/shared/L01_004393E0.c at 3072f221. */
#include "common.h"

extern s32 D_00221F00;
extern s32 D_00221F08;
extern s32 D_003AADD8[];

/* Returns the selected state entry and writes its reported size. */
s32 *func_L01_004BABA8(s32 a0, s32 type, s32 *out) {
    switch (type) {
    case 0xD:
        *out = 4;
        return &D_00221F00;
    case 0xE:
        *out = 0x1C;
        return D_003AADD8;
    case 0xF:
        *out = 0x10;
        return &D_00221F08;
    default:
        return 0;
    }
}

