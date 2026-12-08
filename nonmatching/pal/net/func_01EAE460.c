/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * SIZE ours 140 / disc 136.
 * The compiler moves the input registers and places a final state store in the return delay
 * slot. Retail uses only temporary registers and leaves a nop in that slot. Requires a
 * positive byte count, readable writable payload, and a live aligned permutation state. The
 * neighboring routine suggests a handwritten profile.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01EAE460__pal nonmatching/pal/net/func_01EAE460.c --diff
 */
#include "common.h"
/* Transforms bytes in place and updates the permutation state. */
void func_01EAE460__pal(u8 *c, u8 *p, s32 n) {
    u8 *s;
    u32 i;
    u32 j;
    u8 a;
    u8 b;
    u8 k;

    s = c + 0xC;
    i = c[4];
    *(u32 *)c = *(u32 *)c + n;
    j = c[8];
    do {
        i = i + 5;
        n = n - 1;
        i = i & 0xFF;
        a = s[i];
        j = (j + a) & 0xFF;
        b = s[j];
        s[j] = a;
        s[i] = b;
        a = (a + b) & 0xFF;
        k = *p;
        b = s[k];
        a = s[a];
        j = (j + b) & 0xFF;
        *p++ = a ^ k;
    } while (n != 0);
    c[4] = i;
    c[8] = j;
}
