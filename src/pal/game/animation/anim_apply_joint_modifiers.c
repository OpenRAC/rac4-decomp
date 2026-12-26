/* cflags: -mvu0-use-vf0-vf5 -fno-gcse -fno-cse-follow-jumps @divpad */
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    vu0_q rotation;
    f32 move_x, move_y, move_z, f1C;
    f32 scale_x, scale_y, scale_z, f2C;
} PackedJointPose;

typedef struct JointModifier {
    u8 pad0[3];
    u8 blend_mode;
    PackedJointPose *pose;
    struct JointModifier *next;
    f32 weight;
    vu0_q turn, move, offset;
} JointModifier;

extern vu0_q quat_nlerp(vu0_q, vu0_q, f32);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);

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
void anim_apply_joint_modifiers(JointModifier *node) {
    while (node) {
        vu0_q rotation, scale, offset, node_rotation, node_scale, node_offset;
        vu0_q r, s, o, new_rotation, new_scale, new_offset;

        scale_to(rotation, node->pose->rotation, 4.6566129e-10f);
        scale_to(scale, *(vu0_q *)&node->pose->move_x, 3.7252903e-9f);
        scale_to(offset, *(vu0_q *)&node->pose->scale_x, 1.5258789e-5f);
        node_rotation = node->turn;
        node_scale = node->move;
        node_offset = node->offset;
        s = scale;
        o = offset;
        r = rotation;
        if (node->blend_mode) {
            vu0_q t;
            s32 acc;

            new_rotation = quat_nlerp(r, node_rotation, node->weight);
            t = vu0_load_x(node->weight);
            s = vu0_lerp_acc(s, node_scale, t, acc);
            new_scale = s;
            o = vu0_lerp_acc(o, node_offset, t, acc);
            new_offset = o;
        } else {
            vu0_q a[1], b[1], product[1];

            a[0] = node_rotation;
            b[0] = rotation;
            quat_multiply(product, a, b);
            r = product[0];
            new_rotation = r;
            new_scale = vu0_mul(node_scale, scale);
            new_offset = sum_of(node_offset, offset);
        }
        node->pose->rotation = vu0_scale(new_rotation, vu0_lit_x(2147483648.0f));
        s = vu0_scale(new_scale, vu0_lit_x(268435456.0f));
        node->pose->move_x = vec_x(s);
        node->pose->move_y = vec_y(s);
        node->pose->move_z = vec_z(s);
        o = vu0_scale(new_offset, vu0_lit_x(65536.0f));
        node->pose->scale_x = vec_x(o);
        node->pose->scale_y = vec_y(o);
        node->pose->scale_z = vec_z(o);
        node = node->next;
    }
}
