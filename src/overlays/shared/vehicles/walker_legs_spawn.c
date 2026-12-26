/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Moby Moby;

/* What a moby's class has in common; only its scale is read here. */
typedef struct {
    u8 pad00[0x24];
    f32 scale;
} Class;

struct Moby {
    u8 pad00[0x10];
    union {
        vu0_q position;
        struct {
            f32 x, y, z, w;
        } p;
    } at;
    u8 pad20[0x24 - 0x20];
    Class *class;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32_;
    u16 flags;
    u8 pad36[2];
    u64 light_word;
    u8 pad40[0x70 - 0x40];
    f32 scale;
    u8 pad74[0xB8 - 0x74];
    Moby *parent;
    s16 number;
    u8 padBE[2];
    vu0_q rows[3];
};

/* One joint's state. */
typedef struct {
    u8 pad00[0x40];
} Limb;

typedef struct {
    u8 pad00[0x50];
    s32 f50[2];
    u8 pad58[0xC8 - 0x58];
    s16 sounds[4];
    Moby *legs[4];
    Limb uppers[4];
    vu0_q spots[4];
    f32 angles[4];
    vu0_q ways[4];
    vu0_q feet[4];
    u8 down[4];
    f32 heights[4];
    s8 f2C4[4];
    s32 f2C8[4];
    s32 f2D8[4];
    u8 pad2E8[8];
    Limb lowers[4];
} WalkerLegsVars;

extern Moby *moby_spawn(s32, s32);
extern void moby_delete(Moby *);
extern void moby_add_joint_modifier(Moby *, s32, Limb *);
extern void moby_remove_joint_modifier(Moby *, Limb *);
extern void moby_copy_team_bits(Moby *, Moby *);
extern void walker_leg_measure(Moby *, WalkerLegsVars *);
extern void moby_joint_get_scaled_position(Moby *, s32, vu0_q *);
extern f32 math_atan2(f32, f32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern s32 collision_hit_material(void);
extern s32 walker_leg_solve(Moby *, WalkerLegsVars *, s32, vu0_q *, vu0_q *);

/* Whether a leg can reach a point from where its hip is now. */
static __inline__ s32 reaches(Moby *self, WalkerLegsVars *vars, s32 i, vu0_q spot, vu0_q *foot) {
    vu0_q hip = vu0_turn_point(spot, self->rows, self->at.position);

    return walker_leg_solve(self, vars, i, &hip, foot);
}

/* Gives a vector a new length; the zero vector stays zero. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q weight = vu0_ones();
    vu0_q r, product, sum, scale;
    vu0_q saved[2];
    s32 word, bits, state;

    word = vu0_word(length);
    scale = vu0_word_x(word);
    r = v;
    product = vu0_mul(r, r);
    sum = vu0_sum_lo_xyz(product, weight);
    vu0_rsqrt_by(scale, sum, state);
    bits = vu0_low_word(sum);
    /* FAKEMATCH: no code. The length's word is read once more here, so it does not die in its qmtc2: for the first scheduling pass that
     * step then weighs as much as the address of the leg's angle, which stands before it in the source and goes first, as on the disc. */
    __asm__("" : "=j"(sum) : "0"(sum), "r"(word));
    saved[0] = sum;
    if (bits) {
        r = vu0_times_q(v, state);
    } else {
        r = vu0_clear_xyz(r);
    }
    return r;
}

/* Makes the four legs of a walker and puts each foot on the ground. Returns 0, with no leg left, when one could not be made. */
s32 walker_legs_spawn(Moby *self, WalkerLegsVars *vars) {
    vu0_q spot, foot, z;
    f32 ground, height;
    s32 i, k;
    vu0_q *row;
    Moby *old;

    for (k = 0; k < 2; k++) {
        vars->f50[k] = -1;
    }
    ground = vu0_load_f(&self->at.p.z);
    ground -= 1.5f;
    for (i = 0; i < 4; i++) {
        Moby *leg;

        old = vars->legs[i];
        if (old != 0) {
            leg = old;
        } else {
            if (self->parent->number == 0x2722) {
                leg = moby_spawn(0x2737, 0);
            } else {
                leg = moby_spawn(0x205E, 0);
            }
            vars->legs[i] = leg;
            if (leg == 0) {
                goto out;
            }
            moby_add_joint_modifier(leg, 1, &vars->uppers[i]);
            moby_add_joint_modifier(leg, 3, &vars->lowers[i]);
        }
        moby_copy_team_bits(leg, self);
        leg->scale = leg->class->scale * (self->parent->scale / self->parent->class->scale);
        leg->f30 = 0;
        leg->flags |= 0x102;
        leg->f32_ = self->parent->f32_;
        leg->f31 = 1;
        leg->parent = self->parent;
        leg->light_word = self->parent->light_word;
        vars->f2C4[i] = -1;
        vars->f2C8[i] = 0;
        vars->f2D8[i] = 0;
        if (i == 0) {
            walker_leg_measure(self, vars);
        }
        moby_joint_get_scaled_position(self, i + 1, &spot);
        ((vu0_q *)vars)[i + 0x1E] = spot; /* vars->spots[i] */
        vars->angles[i] = math_atan2(vec_x(spot), vec_y(spot));
        foot = spot;
        z = vu0_const_x(0);
        foot = vu0_set_z(foot, z);
        foot = resized(foot, 3.5f);
        ((vu0_q *)vars)[i + 0x23] = foot; /* vars->ways[i] */
        foot = vu0_turn_point(foot, self->rows, self->at.position);
        height = collision_ground_height(foot, 0, 0, 3.0f, 64.0f);
        vars->heights[i] = height;
        if (height != 0.0f) {
            z = vu0_float_x(height);
            foot = vu0_set_z(foot, z);
        } else {
            z = vu0_load_x_spilled(ground);
            foot = vu0_set_z(foot, z);
        }
        row = (vu0_q *)(i * 16 + (u32)vars); /* row[0x1E] is vars->spots[i], row[0x27] is vars->feet[i] */
        vars->down[i] = 1;
        vars->sounds[i] = collision_hit_material();
        if (!(u8)reaches(self, vars, i, row[0x1E], &foot)) {
            vars->down[i] = 0;
            vars->sounds[i] = -1;
        }
        row[0x27] = foot;
    }
out:
    if (i < 4) {
        for (i = 0; i < 4; i++) {
            if (vars->legs[i] != 0) {
                moby_remove_joint_modifier(vars->legs[i], &vars->uppers[i]);
                moby_remove_joint_modifier(vars->legs[i], &vars->lowers[i]);
                moby_delete(vars->legs[i]);
                vars->legs[i] = 0;
            }
        }
        return 0;
    }
    return 1;
}
