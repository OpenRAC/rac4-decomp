#include "common.h"
#include "names/game.h"
#include "names/levels.h"

extern void ring_effect_set_scale(void *, f32, f32);
extern void moby_delete(void *);
extern void moby_update_bounds(void *);
extern s32 timer_tick_short(void *);
extern void moby_set_state(void *, s32, s32);

/* Updates the ring effect: it grows, turns, fades and is deleted when its frames run out. */
void ring_effect_update(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    f32 alpha;
    f32 bound_radius;
    switch (*((u8 *)moby + 0x20)) {
    case 0:
        *(f32 *)((u8 *)moby + 0x70) *= *(f32 *)(vars + 0x14);
        ring_effect_set_scale(moby, *(f32 *)(vars + 8), *(f32 *)(vars + 0xC));
        alpha = *(f32 *)vars - *(f32 *)(vars + 4);
        *(f32 *)vars = alpha;
        *((u8 *)moby + 0x23) = (s32)alpha;
        bound_radius = *(f32 *)((u8 *)moby + 0xC);
        moby_update_bounds(moby);
        *(f32 *)((u8 *)moby + 0xC) = bound_radius;
        if (timer_tick_short(vars + 0x10) != 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        moby_delete(moby);
        break;
    }
}
