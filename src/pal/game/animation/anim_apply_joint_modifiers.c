/* cflags: -mvu0-use-vf0-vf5 -fno-gcse -fno-cse-follow-jumps @divpad */
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q rotation;
    f32 f10, f14, f18, f1C;
    f32 f20, f24, f28, f2C;
} Pose;

typedef struct Node {
    u8 pad0[3];
    u8 blend;
    Pose *pose;
    struct Node *next;
    f32 part;
    vu0_q rotation, scale, offset;
} Node;

extern vu0_q func_004FF320(vu0_q, vu0_q, f32);
extern void func_00453CB8(vu0_q *, vu0_q *, vu0_q *);

/*
 * All four lanes of v times a constant, into a variable r of the caller. The constant is made right in front of the
 * multiplication and stays in a loop, as in vu0_scale_lit.
 */
#define scale_to(r, v, value)                                                \
    {                                                                        \
        vu0_q v_ = (v), x_;                                                  \
        __asm__("li.s %0, %1" : "=r"(x_) : "F"((f32)(value)));               \
        __asm__("vmulx.xyzw %0, %1, %2x" : "=j"(r) : "j"(v_), "j"(x_));      \
    }

/* The sum of two vectors in all four lanes, as a vector of its own. */
static __inline__ vu0_q sum_of(vu0_q a, vu0_q b) {
    vu0_q r;
    __asm__("vadd.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Apply a list of changes to packed bone poses: blended towards the new pose, or added to the old one. */
void anim_apply_joint_modifiers(Node *node) {
    while (node) {
        vu0_q rotation, scale, offset, node_rotation, node_scale, node_offset;
        vu0_q r, s, o, new_rotation, new_scale, new_offset;

        scale_to(rotation, node->pose->rotation, 4.6566129e-10f);
        scale_to(scale, *(vu0_q *)&node->pose->f10, 3.7252903e-9f);
        scale_to(offset, *(vu0_q *)&node->pose->f20, 1.5258789e-5f);
        node_rotation = node->rotation;
        node_scale = node->scale;
        node_offset = node->offset;
        s = scale;
        o = offset;
        r = rotation;
        if (node->blend) {
            vu0_q t;
            s32 acc;

            new_rotation = func_004FF320(r, node_rotation, node->part);
            t = vu0_load_x(node->part);
            s = vu0_lerp_acc(s, node_scale, t, acc);
            new_scale = s;
            o = vu0_lerp_acc(o, node_offset, t, acc);
            new_offset = o;
        } else {
            vu0_q a[1], b[1], product[1];

            a[0] = node_rotation;
            b[0] = rotation;
            func_00453CB8(product, a, b);
            r = product[0];
            new_rotation = r;
            new_scale = vu0_mul(node_scale, scale);
            new_offset = sum_of(node_offset, offset);
        }
        node->pose->rotation = vu0_scale(new_rotation, vu0_lit_x(2147483648.0f));
        s = vu0_scale(new_scale, vu0_lit_x(268435456.0f));
        node->pose->f10 = vec_x(s);
        node->pose->f14 = vec_y(s);
        node->pose->f18 = vec_z(s);
        o = vu0_scale(new_offset, vu0_lit_x(65536.0f));
        node->pose->f20 = vec_x(o);
        node->pose->f24 = vec_y(o);
        node->pose->f28 = vec_z(o);
        node = node->next;
    }
}
