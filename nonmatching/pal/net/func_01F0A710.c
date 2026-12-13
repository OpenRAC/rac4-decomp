/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 1/352 (1 words differ).
 * First differing word at +0x10C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01F0A710 nonmatching/pal/net/func_01F0A710.c --diff
 */
#include "common.h"
extern char *func_01EE3A98(int);
extern int func_0011A8A0(char *, char *);
extern void func_01F0C090(char *, int);
extern int func_01EE3960(void *);
extern int func_01EE38EC(int *);
extern int func_01EE3AAC(void *);
extern char D_0019E690[], D_0019E658[], D_0019E6A8[];
extern char *D_0016E430[];
int func_01F0A710(void *ctx, int node) {
    int result = 1;
    int i;
    char *value;
    if (!node || func_0011A8A0(D_0019E690, func_01EE3A98(node)))
        func_01F0C090(D_0019E658, 211);
    for (node = func_01EE3960((void *)node); node; node = func_01EE38EC((int *)node)) {
        if (func_01EE3A98(node) && !func_0011A8A0(D_0019E6A8, func_01EE3A98(node)))
            break;
    }
    if (!node || func_0011A8A0(D_0019E6A8, func_01EE3A98(node)))
        func_01F0C090(D_0019E658, 223);
    if (node) {
        value = (char *)func_01EE3AAC((void *)func_01EE3960((void *)node));
        for (i = 0; i < 23; i++) {
            if (value && !func_0011A8A0(value, D_0016E430[i])) {
                result = i;
                break;
            }
        }
    }
    return result;
}
