/* cflags: @ee296 -Os -G0 */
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

extern void func_01EE676C__pal(void *arg0);
extern void func_01EF0B14(s32 arg0, s32 arg1);
extern void func_01F0C470(void **arg0, s32 arg1);
extern s32 func_01EE5BA0(s32 arg0);

/* Destroys a web page: releases its contents, timer, history and three arrays of 0x268-byte
   entries from the end, and frees it when bit 0 of `arg1` is set. */
void func_01EE5BD0__pal(char *page, s32 flags) {
    char *base = page;
    char *s2;
    char *s0, *second;

    s2 = base + 0x3538;
    func_01EE676C__pal(base);
    func_01F0C470((void **)(base + 0x5B24), 2);
    func_01EF0B14((s32)base + 0x5AFC, 2);

    if (s2 != (char *)0) {
        s0 = base + 0x3A08;
        if (s2 != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (s2 != s0);
        }
    }

    second = base + 0x1A9C;
    if (second != (char *)0) {
        s0 = base + 0x3514;
        if (second != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (second != s0);
        }
    }

    if (base != (char *)0) {
        s0 = base + 0x1A78;
        if (base != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (base != s0);
        }
    }

    if ((flags & 1) != 0) {
        func_01EE5BA0((s32)base);
    }
}
