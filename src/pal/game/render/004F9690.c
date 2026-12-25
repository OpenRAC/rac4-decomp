#include "common.h"
#include "names/pal/game.h"

s32 D_0021DFA0 = 0;
s32 D_0021DF94 = 0;
s32 D_0021DF9C = 0;
extern s32 D_0021DF98;
extern s32 D_001DFD74[];
extern s32 D_0021DF50;
extern s32 vram_reserve(s32 *, s32);
extern void level_render_settings_apply(void);
extern void func_004F8F58(void);
extern void func_004F9058(void);
extern void func_004F9260(void);

// Carves three buffers out of the 0x37E000 arena, records them, runs the
// init steps and sets bit 2 of D_0021DF50.
void func_004F9690(void) {
    s32 cur;

    cur = 0x37E000;
    D_0021DFA0 = vram_reserve(&cur, 0x40000);
    D_0021DF94 = vram_reserve(&cur, 0x40000);
    D_0021DF98 = vram_reserve(&cur, 0x400);
    D_0021DF9C = D_001DFD74[0];
    level_render_settings_apply();
    func_004F8F58();
    func_004F9058();
    func_004F9260();
    D_0021DF50 |= 4;
}
