/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B93F8 (src/levels/39_multiplayer_menu/L39_004B9160.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"

typedef struct S_004B93F8 {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ void *f10;
} S_004B93F8;

extern s32 D_00498D88;
extern S_004B93F8 func_00498CF8[];
extern void *D_00498D8C;
extern s32 D_00498D7C;
extern s32 func_00498D80;
extern char D_00466090[];
extern void func_L00_004F7C28(void *);
extern void func_L00_005004A8(void *);
extern void func_L00_004FF1C8(void);
extern void func_L00_005662C8(s32);
extern void func_00126BB0(s32);
extern s32 func_L00_0050CA78(void);

s32 func_L00_004F51F8(void) {
    u32 i;
    u32 j;
    char *p;

    if (D_00498D88 != 0) {
        for (i = 0; i < 6; i++) {
            if (func_00498CF8[i].f10 != 0) {
                func_L00_004F7C28(func_00498CF8[i].f10);
                func_00498CF8[i].f10 = 0;
            }
        }
        if (D_00498D8C != 0) {
            func_L00_005004A8(D_00498D8C);
            D_00498D8C = 0;
        }
        func_L00_004FF1C8();
    }
    func_L00_005662C8(D_00498D7C);
    D_00498D7C = -1;
    func_00126BB0(func_00498D80);
    func_00498D80 = -1;
    p = D_00466090;
    for (j = 0; j < 0x200; j++) {
        p[j] = (u32)((f32)func_L00_0050CA78() / 2147483520.0f * 256.0f);
    }
    return 0;
}
