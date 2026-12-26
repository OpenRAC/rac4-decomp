/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x20];
    u8 state;
} Moby;

typedef struct {
    u8 pad00;
    u8 active;
    u8 pad02;
    u8 dirty;
    u8 pad04[0xC];
    vu0_q turn;
    vu0_q scale;
    u8 pad30[0x10];
    f32 angle[4];
    f32 speed[4];
    f32 target[4];
    f32 factor;
    u8 pad74[4];
    Moby *owner;
} JointModifier;

extern f32 D_00222DEC;
extern void moby_remove_joint_modifier(void *, s64);
extern f32 angle_spring_step(f32 *, f32 *, f32, f32, f32, f32, s32);
extern void moby_add_joint_modifier(Moby *, void *, JointModifier *);
extern void moby_get_scaled_joint_matrix(Moby *, void *, vu0_q *);
extern void matrix_normalize_rows_shared(vu0_q *);
extern void matrix_to_quaternion(vu0_q *, vu0_q *);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* v with the w of a - v. */
static __inline__ vu0_q sub_from_w(vu0_q v, vu0_q a) {
    __asm__("vsub.w %0, %1, %0" : "+j"(v) : "j"(a));
    return v;
}

static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *m) {
    s32 acc;
    vu0_q x = m[0], y = m[1], z = m[2];
    vu0_q p = a[0], q = a[1], r = a[2];

    out[0] = vu0_turn_row(p, x, y, z, acc);
    out[1] = vu0_turn_row(q, x, y, z, acc);
    out[2] = vu0_turn_row(r, x, y, z, acc);
}

/* Three rows into columns, 0 as the fourth row. */
static __inline__ void transpose(vu0_q *out, const vu0_q *in) {
    vu0_q a = in[0], b = in[1], c = in[2];
    vu0_q cd, cd2, ab, ab2;

    ab = vu0_low_pair(b, a);
    ab2 = vu0_high_pair(b, a);
    cd = vu0_low_pair(0, c);
    cd2 = vu0_high_pair(0, c);
    out[0] = vu0_lower_pair(cd, ab);
    out[1] = vu0_upper_pair(cd, ab);
    out[2] = vu0_lower_pair(cd2, ab2);
}

#define multiply3(out, a, m, acc)                              \
    __extension__({                                            \
        vu0_q x_ = (m)[0], y_ = (m)[1], z_ = (m)[2];           \
        vu0_q p_ = (a)[0], q_ = (a)[1], w_ = (a)[2];           \
        (out)[0] = vu0_turn_row(p_, x_, y_, z_, acc);          \
        (out)[1] = vu0_turn_row(q_, x_, y_, z_, acc);          \
        (out)[2] = vu0_turn_row(w_, x_, y_, z_, acc);          \
    })

/* A size in x, y and z. */
static __inline__ vu0_q same_xyz(f32 size) {
    vu0_q xy = vu0_quad_floats(size, size);
    vu0_q zw = vu0_pair_mixed(size, 0.0f);

    return vu0_join(xy, zw);
}

/* Turns a quaternion into the opposite turn. */
static __inline__ vu0_q turned_back(const vu0_q *q) {
    return sub_from_w(*q, vu0_clear());
}

/* Drives a joint modifier for one frame: springs its angles to the target, adds it to the moby
   or removes it once at rest, and computes its turn and scale. */
void moby_joint_modifier_drive(Moby *moby, JointModifier *layer, void *point, f32 stiffness, f32 damping) {
    if (layer->owner != 0) {
        if (layer->owner == moby) {
            goto test;
        }
        if (layer->active != 0 && layer->owner->state < 127) {
            moby_remove_joint_modifier(layer->owner, (s64)layer);
        }
        layer->active = 0;
    }
    layer->owner = moby;
test:
    if (layer->target[0] == 0.0f && layer->target[1] == 0.0f && layer->target[2] == 0.0f && layer->factor == 1.0f &&
        fabs_asm(layer->angle[0]) < 0.005f && fabs_asm(layer->angle[1]) < 0.005f && fabs_asm(layer->angle[2]) < 0.005f) {
        if (layer->active != 0) {
            moby_remove_joint_modifier(moby, (s64)layer);
        }
    } else {
        vu0_q part[4];
        vu0_q basis[3];
        vu0_q inverse[3];
        vu0_q old[3];
        vu0_q turn[3];
        s32 state, acc, acc2, i;

        angle_spring_step(&layer->angle[0], &layer->speed[0], layer->target[0], stiffness, damping, 0.0f, 0);
        angle_spring_step(&layer->angle[1], &layer->speed[1], layer->target[1], stiffness, damping, 0.0f, 0);
        angle_spring_step(&layer->angle[2], &layer->speed[2], layer->target[2], stiffness, damping, 0.0f, 0);
        if (layer->active == 0) {
            moby_add_joint_modifier(moby, point, layer);
        }
        vu0_quat_rows(old, turned_back(&layer->turn), state, acc2);
        for (i = 0; i < 9; i++) {
            D_00222DEC = ((f32 *)old)[i];
            /* FAKEMATCH: no code. Nothing on the disc reads this word. Without the asm the reorg pass moves the store into the delay slot of
             * the loop's branch; it stops its search at an asm and takes the load from the top of the loop instead (bgezl), as on the disc.
             * "+m" names the stored word, so that the asm stays right behind the store. */
            __asm__("" : "+m"(D_00222DEC));
        }
        euler_basis(turn, layer->angle);
        moby_get_scaled_joint_matrix(moby, point, part);
        multiply(basis, old, part);
        matrix_normalize_rows_shared(basis);
        copy_rows(inverse, basis);
        transpose(inverse, inverse);
        {
            vu0_q rows[3];
            s32 acc3;

            copy_rows(rows, basis);
            multiply3(turn, rows, turn, acc3);
            multiply3(turn, turn, inverse, acc3);
        }
        matrix_to_quaternion(&layer->turn, turn);
        layer->scale = vu0_set_xyz(layer->scale, same_xyz(layer->factor));
        layer->dirty = 0;
        qzero_r(&layer->target);
        layer->factor = 1.0f;
    }
}
