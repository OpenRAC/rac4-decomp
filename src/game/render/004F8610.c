#include "common.h"
#include "names/game.h"

extern s32 D_0021DEC8;
extern s32 D_0021DF10;
extern s32 D_1DFCF4[];
extern s32 D_0021DF18;
extern s32 D_0021DF0C;
extern s32 D_0021DF14;
extern s32 vram_reserve(s32 *p, s32 n);
extern void func_004F7ED8(void);
extern void func_004F7FD8(void);
extern void func_004F81E0(void);
extern void level_render_settings_apply(void);

// Fills a 16-byte record with 0x37E000, stores three queries into globals, runs four setup calls and sets bit 2 of D_0021DEC8.
void func_004F8610(void) {
    s32 buf[4];

    buf[0] = 0x37E000;
    D_0021DF18 = vram_reserve(buf, 0x40000);
    D_0021DF0C = vram_reserve(buf, 0x40000);
    D_0021DF10 = vram_reserve(buf, 0x400);
    D_0021DF14 = D_1DFCF4[0];
    level_render_settings_apply();
    func_004F7ED8();
    func_004F7FD8();
    func_004F81E0();
    D_0021DEC8 |= 4;
}
