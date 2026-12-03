/* Not matching yet: SIZE ours 324 / retail 332 (tools/try_func.py func_01E9DA90 --diff). Not part of the build. */
/* cflags: -G0 */
#include "common.h"

typedef struct Node {
    char _p0[0x10];
    s32 f10;
    char _p14[4];
    u8 *f18;
    u8 *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    char _p30[4];
    u8 *f34;
    struct Node *f38;
    struct Node *f3C;
} Node;

typedef struct Obj {
    char _p0[4];
    s32 f4;
    char _p8[0x10];
    u8 *f18;
    u8 *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    struct Obj *f2C;
} Obj;

extern Node *D_00167EEC;
extern s32 D_00167EF4;
extern void func_0011A370(u8 *, u8 *, s32);
extern s32 func_01E9B700(s32, u8 *, u8 *);

s32 func_01E9DA90(Obj *arg0) {
    Node *n = D_00167EEC;
    Node *b;
    s32 done = 0;

    arg0->f2C = 0;
    while (n != 0) {
        if (n->f10 == arg0->f4) {
            if (n->f28 != 0) {
                u8 *p;
                u8 *src;
                s32 sz;

                n->f2C = 0;
                b = (Node *)n->f34;
                func_0011A370((u8 *)b, arg0->f18, arg0->f20);
                sz = arg0->f20;
                src = n->f34;
                b->f20 = sz;
                b->f18 = src;
                p = (u8 *)b + sz;
                if (arg0->f1C != 0) {
                    if (arg0->f24 > 0) {
                        func_0011A370(p, arg0->f1C, arg0->f24);
                        b->f20 += arg0->f24;
                    }
                }
                b->f2C = 0;
                b->f1C = 0;
                b->f24 = 0;
            } else {
                Node *temp_a0;
                Node *q;
                Node *temp_v0;

                temp_a0 = n->f38;
                b = temp_a0;
                if (temp_a0 == 0) {
                    n->f38 = arg0;
                    done = 1;
                } else {
                    q = b->f2C;
                    if (q == 0) {
                        b->f2C = arg0;
                        done = 1;
                    } else {
                        for (;;) {
                            b = q;
                            done = 1;
                            if (b == 0) break;
                            temp_v0 = b->f2C;
                            q = temp_v0;
                            if (temp_v0 == 0) {
                                b->f2C = arg0;
                                done = 1;
                                break;
                            }
                        }
                    }
                }
            }
            n = 0;
        } else {
            n = n->f3C;
        }
    }
    if (!done) {
        func_01E9B700(D_00167EF4, arg0->f18, arg0->f1C);
    }
    return 0;
}
