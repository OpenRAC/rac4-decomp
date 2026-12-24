/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

typedef struct Type1 {
    u8 pad0[0x4];
    s32 f4;
} Type1;

extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 func_01EE3A98(void *arg0);
extern s32 func_0011A8A0(void *, const u8 *);
extern s32 func_01EF3470(s32 arg0, s32 arg1);
extern s32 func_01EE3960(void *arg0);
extern s32 func_01EE3AAC(void *arg0);
extern char D_0019E3C8[];
extern u8 D_0019E3E0[];
extern char D_0019E468[];
extern char D_0019E470__pal[];
extern u8 *D_0016E490[];
extern s32 D_0016E6DC;

// Asserts the node type name, walks two child keys (asserting and returning when one is missing), then compares the child's name with the two strings of D_0016E490; on a hit sets arg0->f4 = 1 and stores the index in D_0016E6DC.
void func_01F077F8__pal(Type1 *arg0, s32 arg1) {
    s32 p;
    s32 name;
    s32 i;
    u8 **tbl;

    if (func_0011A8A0((void *)func_01EE3A98((void *)arg1), D_0019E3E0) != 0) {
        func_01F0C090(D_0019E3C8, 0x39);
    }
    p = func_01EF3470(arg1, (s32)D_0019E468);
    if (p == 0) {
        func_01F0C090(D_0019E3C8, 0x40);
        return;
    }
    p = func_01EF3470(p, (s32)D_0019E470__pal);
    if (p == 0) {
        func_01F0C090(D_0019E3C8, 0x49);
        return;
    }
    name = func_01EE3AAC((void *)func_01EE3960((void *)p));
    i = 0;
    tbl = D_0016E490;
    while (i < 2) {
        if (name != 0 && func_0011A8A0((void *)name, *tbl) == 0) {
            arg0->f4 = 1;
            D_0016E6DC = i;
            break;
        }
        tbl++;
        i++;
    }
}
