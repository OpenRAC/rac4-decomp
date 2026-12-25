/* cflags: */
/* C from the PAL source src/pal/overlays/shared/enemies/L01_003D55C0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/levels.h"

extern void func_L01_003D73F0(void);
extern void flyer_handle_message(void);
s32 D_L01_00220C88 = (s32)func_L01_003D73F0;
s32 D_L01_00220C90 = (s32)flyer_handle_message;
s32 D_L01_00220C98 = 0;
extern s32 D_L01_003A0EE0[];

/* Returns the data block for the given type and writes its size to *size; 0 for an unknown type. */
s32 *func_L01_003D5238(s32 unused, s32 type, s32 *size) {
    switch (type) {
    case 0:
        *size = 4;
        return &D_L01_00220C88;
    case 0xD:
        *size = 4;
        return &D_L01_00220C90;
    case 0xE:
        *size = 0x1C;
        return D_L01_003A0EE0;
    case 0xF:
        *size = 0x10;
        return &D_L01_00220C98;
    }
    return 0;
}
