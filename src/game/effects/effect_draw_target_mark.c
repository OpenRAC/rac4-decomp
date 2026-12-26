/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xB8 - 0x20];
    s32 parent;
} Moby;

extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, const vu0_q *, u32);
extern s32 D_00221280[2];
extern s32 D_003CFCE8[];

/* Draws a mark at the object, turned along a direction. */
void effect_draw_target_mark(Moby *moby, const vu0_q *direction) {
    vu0_q scaled;

    if (moby != 0 && direction != 0) {
        scaled = *direction;
        scaled = vu0_scale_xyz(scaled, vu0_const_x(0x3A800000));
        ribbon_moby_request_spawn(D_00221280, &moby->position, &scaled, 0x14, 3, 1, D_003CFCE8, moby->parent, direction, 0x7F7F2000);
    }
}
