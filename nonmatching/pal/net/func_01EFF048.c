/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 10/132 (4 words differ). Appends to the list at +0x68E8 with a 64-item limit. The compiled path
 * restores ra before updating the count and restores the other registers afterward.
 * PAL main binds the shared diagnostic D_0019D9E8 to 0019DA68.
 * Reproduce: python3 tools/check_func.py --version pal func_01EFF048 nonmatching/pal/net/func_01EFF048.c
 * --diff
 */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xCC];
    s32 fCC;
    char _p1[0x68E8 - 0xCC - 4];
    s32 f68E8[0x40];
};

void func_01F0C090(char *, s32);
extern char D_0019D9E8[];

void func_01EFF048(Type1 *arg0, s32 arg1) {
    s32 i;

    if (arg1 == 0) {
        func_01F0C090(D_0019D9E8, 0x159);
    }
    i = arg0->fCC;
    if (i >= 0x40) {
        func_01F0C090(D_0019D9E8, 0x15E);
        return;
    }
    arg0->f68E8[i] = arg1;
    arg0->fCC = i + 1;
}
