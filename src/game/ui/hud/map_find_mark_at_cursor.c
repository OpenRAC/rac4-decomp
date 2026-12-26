/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x14];
    Moby *moby;
    s16 f18;
} MapMark;

typedef struct {
    u8 pad0[0x11C];
    f32 x, y;
    u8 pad124[0x24];
    s32 nearest;
    u8 pad14C[0x24];
} Cursor;

extern s32 gui_context_current(void);
extern s32 map_mark_is_cursor_target(s32);
extern MapMark map_marks[];
extern Cursor map_views[];

/* The squared length of the x, y and z lanes. */
static __inline__ f32 square_length(vu0_q v) {
    vu0_q saved[1];
    vu0_q sum = vu0_reduce_xyz(vu0_square(v), vu0_ones());
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Finds the listed moby that is closest to the player's cursor. */
void map_find_mark_at_cursor(void) {
    s32 i;
    f32 best = 1e10f;
    Cursor *cursor = &map_views[gui_context_current()];
    vu0_q point;

    cursor->nearest = -1;
    point = pcpyld_asm(0, vu0_load_xy(cursor->x, cursor->y));
    for (i = 0; i < 64; i++) {
        if (map_mark_is_cursor_target(i)) {
            f32 distance = square_length(vu0_sub_xyz(map_marks[i].moby->position, point));
            if (distance < best) {
                cursor->nearest = i;
                best = distance;
            }
        }
    }
}
