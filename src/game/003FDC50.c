/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004F5630 (src/levels/39_multiplayer_menu/L39_004F55A0.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct S { void *buf; s32 pad[2]; u32 n; } S;
typedef struct S2 { void *buf; u32 n; } S2;

extern void func_00403330(void *dst, const void *src, u32 n);

/* Copies b into a when both have the same length, otherwise returns 6.
 * Parameters: a (destination buffer and its length at +0xC), b (source pointer and length). Returns 0 or 6. */
s32 func_003FDC50(S *a, S2 *b) {
    if (a->n != b->n) {
        return 6;
    }
    func_00403330(a->buf, b->buf, a->n);
    return 0;
}
