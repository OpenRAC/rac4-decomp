#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad0[0xAC];
    u8 *pvars;
} Moby;

f32 D_00220F04 = 0.0f;

extern f32 math_cos(f32);
extern f32 angle_add_pal(f32, f32);
extern u32 color_mix_pal(u32, u32, f32);
extern void draw_billboard(void *, s32, u32, s32, f32, f32, f32);
extern void moby_joint_world_position_pal(Moby *, s32, void *);
extern void hook_glow_draw_arcs(Moby *);

void hook_glow_draw(Moby *m) {
    f32 t;
    f32 a;
    f32 b;
    f32 c;
    f32 k15 = 0.15f;
    f32 k125 = 0.125f;
    f32 zero;
    u8 *p;
    u32 c0;
    u32 c1;
    u32 c2;

    p = m->pvars;
    D_00220F04 = angle_add_pal(D_00220F04, k15);
    p += 0x50;
    moby_joint_world_position_pal(m, 1, p);
    zero = 0.0f;
    t = (math_cos(D_00220F04) + 1.0f) * 0.5f;
    a = t * k125 + k125;
    b = t * 0.0625f + 0.0625f;
    c = t * 0.19999999f + k15;
    c0 = color_mix_pal(0x2F007F00, 0x3F007F00, t);
    c1 = color_mix_pal(0x2F7F7F7F, 0x5F7F7F7F, t);
    c2 = color_mix_pal(0x10208040, 0x10208040, t);
    hook_glow_draw_arcs(m);
    draw_billboard(p, 0x31, c0, 1, a, k125, zero);
    draw_billboard(p, 0x31, c1, 1, b, 0.124f, zero);
    draw_billboard(p, 0xB, c2, 1, c, 0.123f, zero);
}
