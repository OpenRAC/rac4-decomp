#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern f32 func_L00_005BCE00(f32);
extern u32 func_L00_005BD140(u32 a, u32 b, f32 t);
extern void func_L00_005BC348(void *, s32, s32, s32, f32, f32, f32);
extern void func_L00_005DE048(void *, s32, void *);
extern void hook_glow_draw_arcs(void *);
f32 hook_glow_phase = 0.0f;

/* Draws the glow at the hook gadget's second joint: advances a shared pulse phase and draws
   three flares whose size and color follow it. */
void hook_glow_draw(u8 *moby) {
    u8 *vars;
    u8 *glow_position;
    f32 pulse;
    f32 size_a;
    f32 size_b;
    f32 size_c;
    u32 color_a;
    u32 color_b;
    u32 color_c;

    vars = *(u8 **)(moby + 0xAC);
    hook_glow_phase = func_L00_005BCFE8(hook_glow_phase, 0.125f);
    glow_position = vars + 0x50;
    func_L00_005DE048(moby, 1, glow_position);
    pulse = (func_L00_005BCE00(hook_glow_phase) + 1.0f) * 0.5f;
    size_a = pulse * 0.125f + 0.125f;
    size_b = pulse * 0.0625f + 0.0625f;
    size_c = pulse * 0.19999999f + 0.15f;
    color_a = func_L00_005BD140(0x2F007F00, 0x3F007F00, pulse);
    color_b = func_L00_005BD140(0x2F7F7F7F, 0x5F7F7F7F, pulse);
    color_c = func_L00_005BD140(0x10208040, 0x10208040, pulse);
    hook_glow_draw_arcs(moby);
    func_L00_005BC348(glow_position, 0x31, color_a, 1, size_a, 0.125f, 0.0f);
    func_L00_005BC348(glow_position, 0x31, color_b, 1, size_b, 0.12399999797f, 0.0f);
    func_L00_005BC348(glow_position, 0xB, color_c, 1, size_c, 0.12300000340f, 0.0f);
}
