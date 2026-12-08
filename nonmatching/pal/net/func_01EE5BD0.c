/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
/*
 * PAL near match. Stock verdict: BYTES 34/288 (30 words differ).
 * Stock positional PAL relocation audit: 4/4 references agree in both carriers.
 * The object and array-base register placement, virtual-table temporary, and final reverse
 * loop differ.
 * The input must be a live context with three initialized arrays of 0x268-byte elements. The
 * reverse traversal releases the base element as in PAL.
 * Both direct 01EEEE20 call sites ignore the result. The optional final 01EE5BA0 call keeps
 * its existing s32 address-word interface. The private virtual destructor type remains to be
 * reconciled.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EE5BD0__pal nonmatching/pal/net/func_01EE5BD0.c --diff
 */
#include "common.h"

typedef struct Node Node;
typedef struct NodeVtbl {
    char pad[8];
    void (*unk8)(Node *, s32);
} NodeVtbl;

struct Node {
    char pad[0x264];
    NodeVtbl *vtbl;
};

extern void func_01EE676C(void *arg0);
extern void func_01EF0B14(s32 arg0, s32 arg1);
extern void func_01F0C470(void **arg0, s32 arg1);
extern s32 func_01EE5BA0(s32 arg0);

void func_01EE5BD0__pal(char *arg0, s32 arg1) {
    char *s0;
    char *s2 = arg0 + 0x3538;
    char *base = arg0;
    func_01EE676C(arg0);
    func_01F0C470((void **)(base + 0x5B24), 2);
    func_01EF0B14((s32)(u32)(base + 0x5AFC), 2);

    if (s2 != 0) {
        s0 = base + 0x3A08;
        if (s2 != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (s2 != s0);
        }
    }

    s2 = base + 0x1A9C;
    if (s2 != (char *)0) {
        s0 = base + 0x3514;
        if (s2 != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (s2 != s0);
        }
    }

    if (base != (char *)0) {
        s0 = base + 0x1A78;
        if (base != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (s0 != base);
        }
    }

    if ((arg1 & 1) != 0) {
        func_01EE5BA0((s32)(u32)base);
    }
}
