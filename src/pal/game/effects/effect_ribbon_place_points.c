/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0xAC];
    u8 *vars;
    u8 padB0[0x10];
    vu0_q rows[3];
} Moby;

extern f32 ring_point_cosines[];
extern f32 ring_point_sines[];
extern s32 D_00221388;
extern void ribbon_group_set_point_position(s32 *, u8 *, s32, vu0_q *);

/* Places eleven points around the object, scaled by two tables, and writes each into the slot table. */
void effect_ribbon_place_points(Moby *moby, f32 t) {
    u8 *vars = moby->vars;
    vu0_q pos;
    vu0_q add = *(vu0_q *)(vars + 0x40);
    s32 i;

    for (i = 0; i < 11; i++) {
        vu0_q v = 0;
        v = vu0_set_x(v, vu0_float_x(t * ring_point_cosines[i]));
        v = vu0_set_y(v, vu0_float_x(t * ring_point_sines[i]));
        pos = vu0_turn(v, moby->rows);
        pos = vu0_add_xyz(pos, add);
        ribbon_group_set_point_position(&D_00221388, vars + 0x80, i, &pos);
    }
}
