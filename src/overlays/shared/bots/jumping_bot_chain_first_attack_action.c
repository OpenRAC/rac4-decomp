/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x4FE];
    s16 next;
} State;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    State *state;
    u8 padB0[0x48];
    f32 heading;
} Object;

extern vu0_q jumping_bot_get_target_position(Object *obj);
extern f32 math_atan2(f32 x, f32 y);
extern f32 angle_distance(f32 a, f32 b);
extern void jumping_bot_enter_attack(Object *obj, s32 mode);
extern void jumping_bot_enter_random_state(Object *obj);

/* Mode 4: when the target point is within 4 units (xy) and within 60 degrees of the heading,
   switches to mode 2; otherwise keeps approaching. */
s32 jumping_bot_chain_first_attack_action(Object *obj, s32 mode)
{
    union { vu0_q q; f32 x; } slot;
    State *st = obj->state;
    vu0_q target;
    vu0_q pos;
    vu0_q d;
    s32 close;

    if (mode == 4) {
        close = 0;
        target = jumping_bot_get_target_position(obj);
        pos = obj->position;
        /* d = pos - target (xyz) */
        d = vu0_sub_xyz(pos, target);
        /* slot.x = d.x^2 + d.y^2 */
        slot.q = vu0_sum_xy(vu0_square(d));
        if (vu0_read_x(slot.q) < 16.0f) {
            if (angle_distance(obj->heading,
                              math_atan2(vec_x(target) - vec_x(pos), vec_y(target) - vec_y(pos)))
                < 1.0471976f) {
                close = 1;
            }
        }
        if ((u8)close) {
            st->next = 1;
            jumping_bot_enter_attack(obj, 1);
        } else {
            jumping_bot_enter_random_state(obj);
        }
    }
    return 1;
}
