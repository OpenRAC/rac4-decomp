/* cflags: -fno-cse-follow-jumps -fno-cse-skip-blocks @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    vu0_q f0;
    f32 f10;
    f32 f14;
    f32 f18;
    s32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    s32 f2C;
} Pose;

typedef struct Node {
    u8 pad0[3];
    u8 f3;
    Pose *f4;
    struct Node *f8;
    f32 fC;
    vu0_q f10;
    vu0_q f20;
    vu0_q f30;
} Node;

extern vu0_q func_004FE2B0(vu0_q, vu0_q, f32);
extern void func_004534A0(vu0_q *, vu0_q *, vu0_q *);

static __inline__ vu0_q turned(vu0_q a, vu0_q b) {
    vu0_q *first = &a;
    vu0_q *second = &b;
    vu0_q product;

    func_004534A0(&product, first, second);
    return product;
}

/* Walks a list of nodes and rewrites the packed pose of each: a turn, a place and a scale, unpacked from their fixed-point
 * ranges. With f3 set the pose is blended with the node's own by fC, else the node's own pose is applied on top of it.
 * The result is packed again. */
void anim_apply_joint_modifiers(Node *node) {
    while (node != NULL) {
        vu0_q ownTurn = node->f10;
        vu0_q ownMove = node->f20;
        vu0_q ownScale = node->f30;
        vu0_q turn = vu0_scale_lit4(node->f4->f0, 4.656613e-10f);
        vu0_q move = vu0_scale_lit4(*(vu0_q *)&node->f4->f10, 3.7252903e-09f);
        vu0_q scale = vu0_scale_lit4(*(vu0_q *)&node->f4->f20, 1.5258789e-05f);
        vu0_q newTurn = turn;
        vu0_q newMove = move;
        vu0_q newScale = scale;
        vu0_q outTurn, outMove, outScale;

        if (node->f3) {
            vu0_q part;
            s32 acc;

            outTurn = func_004FE2B0(newTurn, ownTurn, node->fC);
            part = vu0_load_x(node->fC);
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
        node->f4->f0 = vu0_scale(newTurn, vu0_lit_x(2147483648.0f));
        newMove = vu0_scale(newMove, vu0_lit_x(268435456.0f));
        node->f4->f10 = vec_x(newMove);
        node->f4->f14 = vec_y(newMove);
        node->f4->f18 = vec_z(newMove);
        newScale = vu0_scale(newScale, vu0_lit_x(65536.0f));
        node->f4->f20 = vec_x(newScale);
        node->f4->f24 = vec_y(newScale);
        node->f4->f28 = vec_z(newScale);
        node = node->f8;
    }
}
