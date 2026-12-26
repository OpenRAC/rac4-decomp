/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { vu0_q f0; f32 phase; u8 pad14[0x2C]; } DoorPart;
typedef struct { s32 index[2]; s32 id[2]; u8 pad10[0x30]; DoorPart limbs[2]; } Vars;
typedef struct { u8 pad0[0xAC]; Vars *vars; } Moby;
typedef struct { u8 pad0[0x100]; } Node;

typedef struct { Node *value; } NodeRef;
extern NodeRef D_L08_00222714;
extern f32 math_ease_cosine(f32);
extern void door_flat_part_move(s32, Node *, f32);

/* Swings the moby's two arms by the sine of its phase. */
void door_swing_flat_parts(Moby *moby) {
    Vars *vars = moby->vars;
    f32 angle = math_ease_cosine(vars->limbs[1].phase) * -7.5f;
    vu0_q shift = vu0_float_x(angle * 1024.0f);
    s32 *index = vars->index;
    DoorPart *limb = vars->limbs;
    s32 node;
    s32 i;

    for (i = 0; i < 2; i++) {
        limb->f0 = vu0_set_x(limb->f0, shift);
        limb++;
        node = index[0];
        door_flat_part_move(index[2], &D_L08_00222714.value[node], -angle);
        index++;
    }
}
