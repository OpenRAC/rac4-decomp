/* cflags: -fno-cse-follow-jumps -fno-cse-skip-blocks @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q turn;
    f32 move_x;
    f32 move_y;
    f32 move_z;
    s32 f1C;
    f32 scale_x;
    f32 scale_y;
    f32 scale_z;
    s32 f2C;
} PackedJointPose;

typedef struct JointModifier {
    u8 pad0[3];
    u8 blend_mode;
    PackedJointPose *pose;
    struct JointModifier *next;
    f32 weight;
    vu0_q turn;
    vu0_q move;
    vu0_q scale;
} JointModifier;

extern vu0_q quat_nlerp(vu0_q, vu0_q, f32);
extern void quat_multiply(vu0_q *, vu0_q *, vu0_q *);

static __inline__ vu0_q turned(vu0_q a, vu0_q b) {
    vu0_q *first = &a;
    vu0_q *second = &b;
    vu0_q product;

    quat_multiply(&product, first, second);
    return product;
}

/* Walks a list of nodes and rewrites the packed pose of each: a turn, a place and a scale, unpacked from their fixed-point
 * ranges. With f3 set the pose is blended with the node's own by fC, else the node's own pose is applied on top of it.
 * The result is packed again. */
void anim_apply_joint_modifiers(JointModifier *node) {
    while (node != NULL) {
        vu0_q ownTurn = node->turn;
        vu0_q ownMove = node->move;
        vu0_q ownScale = node->scale;
        vu0_q turn = vu0_scale_lit4(node->pose->turn, 4.656613e-10f);
        vu0_q move = vu0_scale_lit4(*(vu0_q *)&node->pose->move_x, 3.7252903e-09f);
        vu0_q scale = vu0_scale_lit4(*(vu0_q *)&node->pose->scale_x, 1.5258789e-05f);
        vu0_q newTurn = turn;
        vu0_q newMove = move;
        vu0_q newScale = scale;
        vu0_q outTurn, outMove, outScale;

        if (node->blend_mode) {
            vu0_q part;
            s32 acc;

            outTurn = quat_nlerp(newTurn, ownTurn, node->weight);
            part = vu0_load_x(node->weight);
            outMove = vu0_lerp_acc(newMove, ownMove, part, acc);
            outScale = vu0_lerp_acc(newScale, ownScale, part, acc);
        } else {
            outTurn = turned(ownTurn, turn);
            outMove = vu0_mul(ownMove, move);
            outScale = vu0_sum(ownScale, scale);
        }

        newTurn = outTurn;
        newMove = outMove;
        newScale = outScale;
        node->pose->turn = vu0_scale(newTurn, vu0_lit_x(2147483648.0f));
        newMove = vu0_scale(newMove, vu0_lit_x(268435456.0f));
        node->pose->move_x = vec_x(newMove);
        node->pose->move_y = vec_y(newMove);
        node->pose->move_z = vec_z(newMove);
        newScale = vu0_scale(newScale, vu0_lit_x(65536.0f));
        node->pose->scale_x = vec_x(newScale);
        node->pose->scale_y = vec_y(newScale);
        node->pose->scale_z = vec_z(newScale);
        node = node->next;
    }
}
