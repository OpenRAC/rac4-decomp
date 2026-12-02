/* cflags: @ee29 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * SIZE ours 60 / disc 64. Recognizes six ASCII separators. The candidate has two returns and retail has one.
 * The equal-size SN -O1 probe differs by 42 out of 64 bytes across 15 words. No relocations.
 * Run python3 tools/check_func.py --version pal func_01EEE07C
 * nonmatching/pal/net/func_01EEE07C.c --diff.
 */
#include "common.h"

s32 func_01EEE07C(s32 ch)
{
    if (ch == ' ' || ch == '\f' || ch == '\n' ||
        ch == '\r' || ch == '\t') {
        return 1;
    }
    return ch == '\v';
}
