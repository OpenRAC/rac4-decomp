/* PAL SCES_532.85 near miss.
 * SIZE ours 164 / disc 156. An extra saved register and hoisted stack address shift the first loop. The
 * second loop keeps its limit in s4 and moves the countdown into the call delay slot.
 * Retains the first string after the four-byte prefix and expands the last four into 24-byte slots in reverse
 * order. The existing archived object matches the latest preferred structural candidate. The position-based
 * audit compares both call relocations at shifted offsets. Retail JALs at +0x2C and +0x70 independently
 * resolve to func_0011AB04 and func_0011A9EC.
 * Run python3 tools/check_func.py --version pal func_L00_0077A3E8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0077A3E8.c --diff from the
 * official clone.
 */
#include "common.h"

extern s32 func_0011AB04(char *);
extern char *func_0011A9EC(char *, char *);

/* Splits five packed strings at arg0+4 and copies the last four into 0x18-byte slots. */
void func_L00_0077A3E8(u8 *arg0) {
    char *cursor;
    char *ptrs[5];
    char **walk;
    char **rev;
    s32 i;
    s32 off;
    s32 limit;
    char *dst;
    char *src;
    s32 len;

    cursor = (char *)(arg0 + 4);
    i = 4;
    walk = ptrs;
    do {
        *walk = cursor;
        len = func_0011AB04(cursor);
        walk++;
        cursor += len + 1;
        i--;
    } while (i >= 0);
    limit = 4;
    rev = &ptrs[5];
    off = 0x64;
    i = 4;
    do {
        rev--;
        dst = (char *)(arg0 + off);
        src = *rev;
        if (limit < i) {
            dst = 0;
        }
        i--;
        func_0011A9EC(dst, src);
        off -= 0x18;
    } while (i > 0);
}
