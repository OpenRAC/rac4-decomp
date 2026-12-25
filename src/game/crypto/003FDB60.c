/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5540 (src/levels/39_multiplayer_menu/L39_004F5540.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct S { void *src; void *dst; s32 pad; u32 n; } S;

extern void func_00403330(void *dst, const void *src, u32 n);

/* Copies p->n bytes from p->src to p->dst (func_00403330) and returns 0. */
s32 func_003FDB60(S *copy) {
    func_00403330(copy->dst, copy->src, copy->n);
    return 0;
}
