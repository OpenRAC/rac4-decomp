/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *pvars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q rotation;
} Object;

typedef struct Vars {
    u8 pad0[0x10];
    f32 f10;
    u8 pad14[8];
    Object *ground_moby;
    u8 pad20[0x20];
    vu0_q local_offset;
    vu0_q fall_point;
} Vars;

typedef struct {
    u8 pad0[0x18];
    Object *moby;
    u8 pad1C[4];
    vu0_q position;
} Hit;

extern Hit D_L01_00242440;
extern vu0_q collision_hit_point;
extern s32 zone_point_is_in_current_zone(vu0_q);
extern void func_00474368(void *, s32, s32);
extern void moby_joint_offset_to_world(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern vu0_q gravity_move_point(vu0_q, vu0_q, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 moby_is_crate(Object *);
extern s32 moby_pvar_header_word08(Object *);
extern void joint_to_local_frame(Object *, Object *, vu0_q, vu0_q *, vu0_q *, vu0_q *);

/* Whether a is not above b. */
static __inline__ s32 below(f32 a, f32 b) {
    return a <= b;
}

/* Keeps an object on the ground: carried along by what it stands on, else falling. */
void repair_drone_stick_to_ground(Object *moby) {
    vu0_q turn[1], start[1], end[1];
    Vars *pvars = moby->pvars;
    f32 height;
    s32 found;
    u8 on;

    if (!zone_point_is_in_current_zone(moby->position)) {
        func_00474368(moby, 6, -1);
        return;
    }
    if (pvars->ground_moby != 0) {
        turn[0] = 0;
        moby_joint_offset_to_world(moby, pvars->ground_moby, pvars->local_offset, turn, &moby->position, turn);
    }
    found = 0;
    start[0] = gravity_move_point(moby->position, moby->position, -0.5f);
    end[0] = gravity_move_point(moby->position, moby->position, 1.5f);
    if (coll_test_line(start, end, 2, moby, 0)) {
        found = 1;
        height = vu0_lane_z(collision_hit_point);
    } else {
        height = ((f32 *)end)[2];
    }
    if (found && D_L01_00242440.moby != 0) {
        if (moby_is_crate(D_L01_00242440.moby)) {
            moby->position = vu0_set_xy(moby->position, D_L01_00242440.moby->position);
            pvars->fall_point = vu0_set_xy(pvars->fall_point, D_L01_00242440.moby->position);
            pvars->fall_point = moby->position = vu0_copy_z(moby->position, D_L01_00242440.position);
            pvars->fall_point = gravity_move_point(moby->position, pvars->fall_point, -0.5f);
        } else if (pvars->ground_moby == 0 && moby_pvar_header_word08(D_L01_00242440.moby)) {
            pvars->ground_moby = D_L01_00242440.moby;
            joint_to_local_frame(moby, pvars->ground_moby, moby->position, &moby->rotation, &pvars->local_offset, turn);
        }
    }
    on = below(vec_z(moby->position), height);
    if (on) {
        moby->position = vu0_set_z(moby->position, vu0_float_x(height));
        pvars->f10 = 0.0f;
    } else {
        if (pvars->ground_moby != 0) {
            pvars->local_offset = vu0_sub_z(pvars->local_offset, vu0_load_x(pvars->f10));
        } else {
            moby->position = vu0_sub_z(moby->position, vu0_load_x(pvars->f10));
        }
        pvars->f10 += 0.00392f;
        pvars->f10 = pvars->f10 > 0.3f ? 0.3f : pvars->f10;
    }
    pvars->fall_point = gravity_move_point(moby->position, moby->position, -0.5f);
}
