/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *cls;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 flags;
    u8 pad36[2];
    u64 light_word;
    u8 pad40[0x30];
    f32 scale;
    u8 pad74[0xB8 - 0x74];
    struct Moby *owner;
    s16 class_id;
    u8 padBE[2];
    vu0_q basis[3];
} Moby;

typedef struct {
    u8 pad00[0x40];
} Limb;

/* The vehicle's own data: how it stands and where its four feet are. */
typedef struct {
    u8 pad00[0x50];
    s32 f50[2];
    u8 pad58[0x70];
    s16 ground[4];
    Moby *legs[4];
    Limb upper[4];
    vu0_q offsets[4];
    f32 angles[4];
    vu0_q ways[4];
    vu0_q feet[4];
    u8 landed[4];
    f32 depths[4];
    s8 f2C4[4];
    s32 f2C8[4];
    s32 f2D8[4];
    u8 pad2E8[8];
    Limb lower[4];
} WalkerLegsVars;

extern Moby *moby_spawn_pal(s32, s32);
extern void moby_add_joint_modifier(Moby *, s32, Limb *);
extern void moby_remove_joint_modifier_pal(Moby *, Limb *);
extern void moby_delete_pal(Moby *);
extern s32 collision_hit_material(void);
extern f32 math_atan2_pal(f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void walker_leg_measure(Moby *, WalkerLegsVars *);
extern s32 walker_leg_solve(Moby *, WalkerLegsVars *, s32, vu0_q *, vu0_q *);
extern void moby_joint_get_scaled_position(Moby *, s32, vu0_q *);
extern void moby_copy_team_bits(Moby *, Moby *);

/* A vector laid flat. */
static __inline__ vu0_q flat(vu0_q v) {
    return vu0_set_z(v, vu0_lit_x_once(0.0f));
}

/* Makes a leg of the kind that goes with the vehicle. */
static __inline__ Moby *make_leg(Moby *moby) {
    if (moby->owner->class_id == 0x2722) {
        return moby_spawn_pal(0x2737, 0);
    }
    return moby_spawn_pal(0x205E, 0);
}

/* Looks for the ground below a leg's hip. */
static __inline__ s32 land(Moby *moby, WalkerLegsVars *vars, s32 i, vu0_q *way) {
    vu0_q hip = vu0_turn_point(*(vars->offsets + i), moby->basis, moby->position);

    return walker_leg_solve(moby, vars, i, &hip, way);
}

/* Makes the four legs of a walking vehicle and puts each foot on the ground; removes them again when one is missing. */
s32 walker_legs_spawn(Moby *moby, WalkerLegsVars *vars) {
    vu0_q offset;
    vu0_q way;


    Moby *leg;
    f32 low;
    f32 high;
    s32 i;
    s32 n;


    for (n = 1; n >= 0; n--) {
        vars->f50[n] = -1;
    }
    low = vu0_lane_z(moby->position) - 1.5f;

    for (i = 0; i < 4; i++) {
        if (vars->legs[i] != 0) {
            leg = vars->legs[i];
        } else {
            leg = make_leg(moby);
            vars->legs[i] = leg;
            if (leg == 0) {
                break;
            }
            moby_add_joint_modifier(leg, 1, &vars->upper[i]);
            moby_add_joint_modifier(leg, 3, &vars->lower[i]);
        }
        moby_copy_team_bits(leg, moby);
        leg->scale = leg->cls->scale * (moby->owner->scale / moby->owner->cls->scale);
        leg->f30 = 0;
        leg->flags |= 0x102;
        leg->f32_ = moby->owner->f32_;
        leg->f31 = 1;
        leg->owner = moby->owner;
        leg->light_word = moby->owner->light_word;
        vars->f2C4[i] = -1;
        vars->f2C8[i] = 0;
        vars->f2D8[i] = 0;
        if (i == 0) {
            walker_leg_measure(moby, vars);
        }
        moby_joint_get_scaled_position(moby, i + 1, &offset);
        *(vars->offsets + i) = offset;
        vars->angles[i] = math_atan2_pal(vec_x(offset), vec_y(offset));
        way = offset;
        way = flat(way);
        *(vars->ways + i) = way = vu0_resize_at(&way, 3.5f);
        way = vu0_turn_point(way, moby->basis, moby->position);
        high = collision_ground_height(way, 0, 0, 3.0f, 64.0f);
        vars->depths[i] = high;
        if (high != 0.0f) {
            way = vu0_set_z(way, vu0_float_x(high));
        } else {
            way = vu0_set_z(way, vu0_load_x_spilled(low));
        }
        vars->landed[i] = 1;
        vars->ground[i] = collision_hit_material();
        if (!(u8)land(moby, vars, i, &way)) {
            vars->landed[i] = 0;
            vars->ground[i] = -1;
        }
        *(vars->feet + i) = way;
    }
    if (i < 4) {
        for (i = 0; i < 4; i++) {
            if (vars->legs[i] != 0) {
                moby_remove_joint_modifier_pal(vars->legs[i], &vars->upper[i]);
                moby_remove_joint_modifier_pal(vars->legs[i], &vars->lower[i]);
                moby_delete_pal(vars->legs[i]);
                vars->legs[i] = 0;
            }
        }
        return 0;
    }
    return 1;
}
