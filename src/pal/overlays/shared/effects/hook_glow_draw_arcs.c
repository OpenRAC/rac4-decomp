/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    f32 position[4];
    u8 f10[0x4C];
    Moby *moby;
    u8 f60[4];
    s32 f64;
    u8 f68[8];
} EffectState;

typedef struct {
    u8 f0[0x30];
    EffectState state;
} EffectEntry;

extern EffectEntry electric_arcs_l01[];
extern void owned_arc_jittered_ribbon_draw(Moby *, EffectEntry *);
extern f32 rand_range(f32, f32);
extern void draw_billboard(const f32 *, s32, u32, s32, f32, f32, f32);

/* Draws three randomly sized effects at initialized records for this object. */
void hook_glow_draw_arcs(Moby *moby)
{
    EffectEntry *base = electric_arcs_l01;
    EffectState *position = &base->state;
    EffectEntry *entry;
    s32 i;

    entry = base;
    i = 2;
    do {
        if (position->moby == moby) {
            owned_arc_jittered_ribbon_draw(moby, entry);
            if (position->f64 == 0) {
                draw_billboard(position->position, 0x31, 0x3F007F00U, 1,
                              rand_range(0.125f, 0.25f) * 5.0f, 1.25f, 0.0f);
                draw_billboard(position->position, 0x31, 0x5F7F7F7FU, 1,
                              rand_range(0.0625f, 0.125f) * 5.0f, 1.24f, 0.0f);
                draw_billboard(position->position, 0xB, 0x10003F00U, 1,
                              rand_range(0.15f, 0.35f) * 5.0f, 1.23f, 0.0f);
            }
        }
        position = (EffectState *)((u8 *)position + sizeof(EffectEntry));
        i--;
        entry++;
    } while (i >= 0);
}
