/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BCD28). */
/* best: 7 diff (frame 0x30 vs retail 0x40, save order s0,s1,ra vs s0,ra,s1); body otherwise identical. Looks like ee29 layout; @ee29 needs -fopt-stack removed, cannot test. u64 -> unsigned long needed ("wide integer") */
/* ee29 near miss (needs @ee29 without -fopt-stack): only diff: retail "move a0,v1; sw v0,(a1); jal 4bef28; lw s1,(v1)", ours "move a0; lw s1; jal; sw" (delay slot pick); tried read order, temp for next, *(s32*)n */
typedef struct Type2 {
    char pad0[12]; u32 div;
    char pad1[24]; unsigned long limit;
    unsigned long count;
    char pad2[64]; unsigned long taken;
    unsigned long misses;
    char pad3[24]; s32 xA0;
} Type2;
extern s32 *func_L00_004F8F78(Type2 *, s32, void *);
extern void func_L00_004FAD28(void *);
extern void func_L00_004F8E50(Type2 *);
extern long func_0012FEB0(long, long);

s32 func_L00_004F8B28(Type2 *p, s32 key)
{
    s32 tmp[4];
    s32 *slot;
    s32 *n;
    s32 value;
    p->xA0 = 0;
    slot = func_L00_004F8F78(p, key, tmp);
    n = (s32 *)*slot;
    if (n == 0) { p->misses++; return 0; }
    *slot = n[1];
    value = n[0];
    func_L00_004FAD28(n);
    p->taken++; p->count--;
    if (p->div > 16) { if (p->limit >= func_0012FEB0(p->count << 8, p->div)) { func_L00_004F8E50(p); } }
    return value;
}
