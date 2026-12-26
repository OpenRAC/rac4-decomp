/* cflags: @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count[1];
extern void path_tube_draw(void *, vu0_q, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* Draws the object's linked quads with a scroll phase that repeats every 49 frames. */
void route_gate_draw_beam(void *object) {
    f32 age = game_frame_count[0] % 49;
    vu0_q zero = vu0_pair_const_q(0, 0);
    path_tube_draw(object, pcpyld_asm(vu0_pair_const_q(0xBF800000, 0x3F800000), zero), 13, -1, 0xFF204080, 1, 0.0f, 3.0f, age / -49.0f, 0.2f, 0.6f, 0.8f);
}
