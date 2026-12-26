/* cflags: -mno-split-addresses */
#include "pal/render_context.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 game_frame_count;
extern void draw_ring_strip_shell(u8 *, s32, u128 *, f32, f32, f32, f32, s32, s32, s32, s32);

// Copies three vectors from the first argument plus the second into a local array and
// passes it to `draw_ring_strip_shell` with a value that cycles with the frame counter:
// (`game_frame_count` % ((n * 5 + 2) / 6)) / n * 2 - 1.
// Both PAL call sites explicitly supply zero in t1. This function overwrites it before use.
void draw_cycled_quad(u128 *m, u128 v, f32 x, f32 y, s32 a2, s32 a3, s32 n, s32 unused) {
    u128 buf[4];

    buf[0] = m[0];
    buf[3] = v;
    buf[1] = m[1];
    buf[2] = m[2];
    draw_ring_strip_shell((u8 *)&D_00222C28, 2, buf, 0.1f, x - y, x, (f32)(game_frame_count % ((n * 5 + 2) / 6)) / (f32)n * 2.0f - 1.0f,
                  a3, 0, a2, 2);
}
