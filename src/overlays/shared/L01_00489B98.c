/* cflags: */
/* C from the PAL source src/pal/overlays/shared/L01_0048B240.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

extern void func_L01_0048F2A0(void);
extern void func_L01_0048F2D8(void);
s32 D_L01_00221B70 = (s32)func_L01_0048F2A0;
s32 D_L01_00221B78 = (s32)func_L01_0048F2D8;
extern s32 D_L01_003AA310[];
extern s32 D_L01_00223CA0;

/* Returns the data block for the given type and writes its size to *size; 0 for an unknown type. */
s32 *func_L01_00489B98(s32 a0, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 4;
        return &D_L01_00221B70;
    case 0xB:
        *size = 0x10;
        return &D_L01_00221B78;
    case 0xE:
        *size = 0x1C;
        return D_L01_003AA310;
    case 0xF:
        *size = 0x10;
        return &D_L01_00223CA0;
    }
    return 0;
}
