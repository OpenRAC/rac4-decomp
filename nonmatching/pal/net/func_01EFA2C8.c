/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
/* PAL SCES_532.85 near draft.
 * SIZE ours 156 / disc 160.
 * The clamp drops retail's compare normalization, and the display pointer load moves after two
 * stores. This draft uses the three consumed inputs to the string copy. Requires a terminated
 * source and an initialized, adequately sized writable destination. The ignored result of
 * 01EFA604 still needs the shared declaration.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01EFA2C8__pal nonmatching/pal/net/func_01EFA2C8.c --diff
 */
#include "common.h"
extern u32 func_0011AB04(const char *);
extern void func_01EF9D10(void *);
extern char *func_01EEDDB0(char *, const char *, u32);
extern void func_01EFA604(u8 *, u8 *, s32 *);
extern void func_01EFAA2C(u8 *, s32);

/* Copies the text and refreshes the cursor from the line table. */
void func_01EFA2C8__pal(u8 *arg0, u8 *arg1)
{
    s32 x;
    s32 n;
    s32 z;
    s32 y;
    s32 cursor;
    s32 line;
    s32 *display;
    s32 *p = (s32 *)(arg0 + 0xCC);

    func_01EF9D10(arg0);
    x = (s32)func_0011AB04((const char *)arg1);
    n = *(s32 *)(arg0 + 0xB8);
    z = x + (x < n - 1);
    y = (((x < n) ^ 0) == 0) ? n : z;
    func_01EEDDB0(*(char **)(arg0 + 0xB4), (const char *)arg1, y + 1U);
    func_01EFA604(arg0, *(u8 **)(arg0 + 0xB4), p);
    cursor = *p;
    line = *(s32 *)(arg0 + 0xF8);
    display = *(s32 **)(arg0 + 0x80);
    *(s32 *)(arg0 + 0xD4) = cursor;
    *(s32 *)(arg0 + 0xF4) = line;
    func_01EFAA2C(arg0, *display);
}
