/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
} Buf9840;

typedef struct {
    u8 pad00[0x8B8C];
    u32 f8B8C;
    Buf9840 f8B90;
    Buf9840 f8BA8;
} Ctx9840;

extern char D_0019E470[];
extern void func_01F0C090(char *, s32);
extern void func_01F093F0(Ctx9840 *, Buf9840 *);

static inline s32 buf_full(Buf9840 *b)
{
    return b->f4 >= b->f0;
}

void func_01F09840(Ctx9840 *s1, s32 a1, Buf9840 *s0, u32 s2, u32 s3)
{
    if (s0 != &s1->f8B90 && s0 != &s1->f8BA8) {
        func_01F0C090(D_0019E470, 0x322);
    }
    if (s2 != s0->f8 + s0->f4) {
        func_01F0C090(D_0019E470, 0x323);
    }
    s1->f8B8C += s3;
    s0->f4 += s3;
    if (s0->f0 < s0->f4) {
        func_01F0C090(D_0019E470, 0x329);
    }
    if (buf_full(s0) && s1->f8B90.fC == 0 && s1->f8BA8.fC == 0) {
        func_01F093F0(s1, s0);
    }
}
