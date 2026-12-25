/* Not matching yet: SIZE ours 420 / disc 428 (tools/try_func.py func_0046EE30 --diff). Not part of the build. */
/* cflags: -fno-gcse -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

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

static __inline__ vu0_q add(vu0_q a, vu0_q b) {
    vu0_q sum;

    __asm__("vadd.xyzw %0, %1, %2" : "=j"(sum) : "j"(a), "j"(b));
    return sum;
}

#define lerp(from, to, part, acc)                                                      \
    __extension__({                                                                    \
        vu0_q a_ = (from), b_ = (to), t_ = (part);                                     \
        __asm__("vaddax.xyz ACC, %1, $vf0x" : "=l"(acc) : "j"(a_));                    \
        __asm__("vmsubax.xyz ACC, %2, %3x" : "=l"(acc) : "0"(acc), "j"(a_), "j"(t_));  \
        __asm__("vmaddx.xyz %0, %2, %3x" : "+j"(a_) : "l"(acc), "j"(b_), "j"(t_));     \
        a_;                                                                            \
    })

static __inline__ vu0_q turned(vu0_q a, vu0_q b) {
    vu0_q *first = &a;
    vu0_q *second = &b;
    vu0_q product;

    func_004534A0(&product, first, second);
    return product;
}

/* Changes the packed poses of a list: each one is blended with the node's own pose, or the node's pose is applied on top. */
void func_0046EE30(Node *node) {
    if (node == NULL) {
        return;
    }
next:
    {
        vu0_q ownTurn = node->f10;
        vu0_q ownMove = node->f20;
        vu0_q ownScale = node->f30;
        vu0_q turn = vu0_scale(node->f4->f0, vu0_lit_x(4.656613e-10f));
        vu0_q move = vu0_scale(*(vu0_q *)&node->f4->f10, vu0_lit_x(3.7252903e-09f));
        vu0_q scale = vu0_scale(*(vu0_q *)&node->f4->f20, vu0_lit_x(1.5258789e-05f));

        vu0_q newMove = move;
        vu0_q newScale = scale;

        if (node->f3) {
            vu0_q part;
            s32 acc;

            turn = func_004FE2B0(turn, ownTurn, node->fC);
            part = vu0_load_x(node->fC);
            newMove = lerp(newMove, ownMove, part, acc);
            newScale = lerp(newScale, ownScale, part, acc);
        } else {
            turn = turned(ownTurn, turn);
            newMove = vu0_mul(ownMove, move);
            newScale = add(ownScale, scale);
        }
        node->f4->f0 = vu0_scale(turn, vu0_lit_x(2147483648.0f));
        newMove = vu0_scale(newMove, vu0_lit_x(268435456.0f));
        node->f4->f10 = vec_x(newMove);
        node->f4->f14 = vec_y(newMove);
        node->f4->f18 = vec_z(newMove);
        newScale = vu0_scale(newScale, vu0_lit_x(65536.0f));
        node->f4->f20 = vec_x(newScale);
        node->f4->f24 = vec_y(newScale);
        node->f4->f28 = vec_z(newScale);
        node = node->f8;
        if (node != NULL) {
            goto next;
        }
    }
}
