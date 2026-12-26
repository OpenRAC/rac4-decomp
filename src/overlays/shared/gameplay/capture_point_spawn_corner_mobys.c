/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x2F4];
    s32 spawner_index;
} Vars;
typedef struct {
    s32 f0;
    s32 f4;
    f32 corner_yaw;
} Spark;
struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x36 - 0x20];
    u16 f36;
    u8 pad38[0xAC - 0x38];
    Vars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0xD0 - 0xBE];
    vu0_q fD0;
    u8 padE0[0x10];
    union { Spark spark; struct { u8 pad0[8]; f32 yaw; u8 padC[4]; } a; } u;
};
typedef struct {
    s32 f0;
    void (*f4)(Moby *, Moby *);
} Hooks;

extern u8 *match_rules;
extern Moby *moby_array;
Hooks *capture_node_hooks = 0;
extern Moby *moby_spawn(s32, s32);
extern f32 angle_add(f32, f32);
extern f32 angle_wrap_floor(f32);
extern void moby_update_bounds(Moby *);
extern void moby_copy_placement(void *, void *);
extern void matrix_make_rotation_z(vu0_q *, f32);
extern f32 capture_point_ground_height(Moby *, vu0_q);

/* The class number of an object. */
static __inline__ s16 kind_of(Moby *moby) { return moby->class_id; }
static __inline__ void call_hook(Moby *other, Moby *spark) {
    if (capture_node_hooks && capture_node_hooks->f4) {
        capture_node_hooks->f4(other, spark);
    }
}

/* When the option byte at +0xF is 1, creates four class 0x2554 mobys 4.5 units around the
   object, a quarter turn apart, set on the ground, and hands each to the linked 0x261E moby's
   hook. */
void capture_point_spawn_corner_mobys(Moby *moby) {
    Vars *vars = moby->vars;

    if (match_rules[0xF] == 1) {
        vu0_q turn[3];
        f32 quarter = 1.5707964f;
        f32 yaw;
        vu0_q step;
        s32 i;

        matrix_make_rotation_z(turn, quarter);
        yaw = angle_wrap_floor(angle_add(moby->u.a.yaw, quarter));
        step = vu0_resize_copy(moby->fD0, 4.5f);
        for (i = 0; i < 4; i++) {
            Moby *spark = moby_spawn(0x2554, 0x80);
            if (spark) {
                Spark *state;
                f32 height;
                moby_copy_placement(spark, moby);
                spark->pos = vu0_add_xyz(step, moby->pos);
                height = capture_point_ground_height(moby, spark->pos);
                spark->pos = vu0_set_z(spark->pos, vu0_float_x(height));
                state = &spark->u.spark;
                state->f0 = 0;
                state->f4 = 0;
                state->corner_yaw = yaw;
                moby_update_bounds(spark);
                yaw = angle_wrap_floor(angle_add(yaw, 1.5707964f));
                spark->f36 = (spark->f36 & 0xD7FF) | 0xD000;
                if (vars->spawner_index != -1) {
                    Moby *other = &moby_array[vars->spawner_index];
                    if (other && kind_of(other) == 0x261E) {
                        call_hook(other, spark);
                    }
                }
            }
            step = vu0_turn_self(step, turn);
        }
    }
}
