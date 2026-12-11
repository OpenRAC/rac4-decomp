/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct Node {
    u8 pad0[0x4];
    s32 f4;
    u8 pad8[0x8];
    s32 f10;
    u8 pad14[0x4];
    void *f18;
    u8 *f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    struct Node *f2C;
    u8 pad30[0x4];
    struct Node *f34;
    struct Node *f38;
    struct Node *f3C;
} Node;

extern void *func_0011A370(u8 *, u8 *, s32);
extern s32 func_01E9B700();
extern Node *D_00167EEC[];
extern s32 D_00167EF4[];

/* Matches arg0 against list D_00167EEC to either copy payload into node->f34 or enqueue arg0 onto node->f38. */
s32 func_01E9DA90(Node *arg0) {
    Node *p;
    Node *q;
    s32 queued;
    s32 len;
    void *buf;
    u8 *dst;

    p = D_00167EEC[0];
    queued = 0;
    arg0->f2C = 0;
    while (p != 0) {
        if (p->f10 == arg0->f4) {
            if (p->f28 != 0) {
                p->f2C = 0;
                q = p->f34;
                func_0011A370((u8 *)q, (u8 *)arg0->f18, arg0->f20);
                len = arg0->f20;
                buf = p->f34;
                q->f20 = len;
                q->f18 = buf;
                dst = (u8 *)q + len;
                if (arg0->f1C != 0) {
                    if (arg0->f24 > 0) {
                        func_0011A370(dst, arg0->f1C, arg0->f24);
                        q->f20 += arg0->f24;
                    }
                }
                q->f1C = 0;
                q->f24 = 0;
                q->f2C = 0;
            } else {
                if (p->f38 == 0) {
                    p->f38 = arg0;
                } else {
                    q = p->f38;
                    while (q != 0) {
                        if (q->f2C == 0) {
                            q->f2C = arg0;
                            break;
                        }
                        q = q->f2C;
                    }
                }
                queued = 1;
            }
            p = 0;
        } else {
            p = p->f3C;
        }
    }
    if (queued == 0) {
        func_01E9B700(D_00167EF4[0], arg0->f18, arg0->f1C);
    }
    return 0;
}
