#include "common.h"

typedef struct {
    u8 pad0[0xC8];
    s32 fC8;
    u8 padCC[0x470 - 0xCC];
} Type1;

extern s32 *D_0021DDA4;
extern char D_00222190;
extern u8 D_0022CAE0[];

// For each of *D_0021DDA4 entries, clear a record field and set its scale to 1.
void func_L00_005B2E18(void) {
    s32 i;

    for (i = 0; i < *D_0021DDA4; i++) {
        ((Type1 *)D_0022CAE0)[i].fC8 = 0;
        ((f32 *)&D_00222190)[i] = 1.0f;
    }
}
