/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct { u8 pad0[0x10]; vu0_q q10; u8 b20; u8 pad21[0x49]; u16 h6A; u8 pad6C[0x40]; void *vars; u8 padB0[0xE]; u8 bBE; } Obj;
typedef struct { vu0_q velocity; u8 pad10[0x60]; vu0_q origin; u8 pad80[0x10]; vu0_q direction; u8 padA0[8]; s32 age; f32 wall_distance; } Vars;

extern s32 draw_callbacks;
extern void func_L01_0042B4E0(void *);
extern void func_L01_0042B720(void *);
extern void func_L01_0042B930(void *);
extern void callback_list_append(s32 *, void (*)(void *), void *);
extern void moby_delete(void *);

/* Sets bit 0 of the flags and returns 1 the first time; returns 0 afterwards. */
static __inline__ s32 first_run(u8 *flags) {
    if ((*flags ^ 1) & 1) {
        *flags |= 1;
        return 1;
    }
    return 0;
}

/* Keeps an object inside the radius of its anchor point and queues its draw. */
void func_L01_0042B7E0(Obj *object) {
    Vars *vars = object->vars;
    vu0_q pos;
    vu0_q tmp[1];
    vu0_q offset;
    f32 max_distance;
    f32 distance_squared;
    s32 in_range;
    vu0_q factor;

    if (object->b20 == 0) {
        if (first_run(&object->bBE)) {
            func_L01_0042B4E0(object);
        }
        pos = object->q10;
        offset = vu0_sub_xyz(pos, vars->origin);
        tmp[0] = vu0_sum_xy(vu0_mul(offset, offset));
        distance_squared = vu0_read_x(tmp[0]);
        max_distance = vars->wall_distance;
        in_range = distance_squared < max_distance * max_distance;
        if ((u8)in_range) {
            object->q10 = vu0_add_xyz(pos, vars->velocity);
            func_L01_0042B720(object);
        } else {
            factor = vu0_float_x(max_distance);
            object->q10 = vu0_add_xyz(vars->origin, vu0_scale_xyz(vars->direction, factor));
        }
        vars->age++;
        callback_list_append(&draw_callbacks, func_L01_0042B930, object);
        if (object->h6A > 0x5A) {
            moby_delete(object);
            return;
        }
    }
    if (object->h6A < 0xFFFF) {
        object->h6A++;
    }
}
