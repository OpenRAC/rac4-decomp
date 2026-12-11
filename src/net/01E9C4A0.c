/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01E9D828(void *request, s32 size, void *vectors);
extern s32 func_01E9DCF0(s32 a0, s32 a1);
extern s32 func_01E9DD18(void *p);

typedef struct Node {
    s32 f0;
    u8 f4[0xC];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    struct Node *f24;
    s32 f28;
    u8 f2C[0x8];
    void *f34;
    s32 f38;
    struct Node *f3C;
} Node;

typedef struct {
    u8 f0[0x8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    Node *f18;
    u8 f1C[0x8];
    s32 f24;
} TypeArg3;

typedef struct {
    void *p;
    s32 n;
} TypeIov;

typedef struct {
    TypeIov v[8];
    s32 total;
    s32 count;
} TypeIovList;

extern s32 D_00167EE8[];
extern Node *D_00167EEC;
extern Node *D_00167EF0[];

// Allocate and initialize a request node, register it via func_01E9D828, and link into D_00167EEC/D_00167EF0.
s32 func_01E9C4A0(s32 arg0, s32 arg1, Node **arg2, TypeArg3 *arg3) {
    TypeIovList vectors;
    Node *node;
    s32 err;

    node = NULL;
    *arg2 = NULL;
    for (;;) {
        s32 id;

        vectors.count = 0;
        vectors.total = 0;
        if (func_01E9DCF0((s32)&node, 0x40) != 0) {
            err = -0x21F;
            break;
        }
        func_0011A518(node, 0, 0x40);
        id = D_00167EE8[0];
        node->f10 = id++;
        node->f0 = 0;
        D_00167EE8[0] = id;
        node->f14 = -1;
        node->f18 = arg3->fC;
        node->f1C = arg3->f10;
        node->f20 = arg3->f24;
        node->f28 = arg3->f8;
        if (node->f28 != 0) {
            if (func_01E9DCF0((s32)&node->f34, 0x2000) != 0) {
                err = -0x21F;
                break;
            }
            func_0011A518(node->f34, 0, 0x2000);
        }
        *(Node **)((u8 *)node + 0x24) = arg3->f18;
        err = func_01E9D828(node, 0x40, &vectors);
        *arg2 = node;
        if (D_00167EF0[0] != NULL) {
            D_00167EF0[0]->f3C = node;
            D_00167EF0[0] = node;
        } else {
            D_00167EEC = node;
            D_00167EF0[0] = node;
        }
        break;
    }
    if (err != 0) {
        if (node != NULL) {
            if (node->f34 != NULL) {
                func_01E9DD18(&node->f34);
            }
            func_01E9DD18(&node);
            *arg2 = NULL;
        }
    }
    return err;
}
