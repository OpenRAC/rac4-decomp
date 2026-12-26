#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct {
    u8 v;
} Bool8;

extern s32 tactical_cell_find(s32, s32, u16 *);
extern s32 tactical_cell_get_mark_level(u16, f32 *, vu0_q *, s32);

/* Returns 1 unless a mark on the tactical map cell under the second point blocks the line to the
   first one. */
s32 tactical_map_line_is_clear(vu0_q to, vu0_q *from) {
    u16 sp0 = 0x801;
    f32 sp4;
    vu0_q sp10 = to;
    Bool8 s0;
    vu0_q v = *from;
    f32 fy = vec_y(v) * 0.5f + 0.5f;
    f32 fx = vec_x(v) * 0.5f + 0.5f;
    s32 iy = (s32)fy;
    s32 ix = (s32)fx;

    s0.v = 0;
    if (tactical_cell_find((ix & 0x3F) | ((iy & 0x3F) << 6), ix + (iy << 9), &sp0) != 0) {
        s32 t;
        s0.v = (t = tactical_cell_get_mark_level(sp0, &sp4, &sp10, 0) != 0);
    }
    if (s0.v) {
        return (sp4 <= 1.0f) ? 1 : 0;
    }
    return 1;
}
