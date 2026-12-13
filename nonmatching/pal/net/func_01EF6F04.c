/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 1/572 (1 words differ).
 * First differing word at +0x1CC.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EF6F04 nonmatching/pal/net/func_01EF6F04.c --diff
 */
#include "common.h"
extern s32 func_01EEE12C(void);
extern s32 func_01EEE39C(void);
extern char D_0019CD58[], D_0019CD70[];
extern void func_01F0C090(char *, s32);
extern void func_01EEF814(u8 *, s32, u8 *);
extern s32 func_0011AB04(char *);
extern void func_01EE68FC(u8 *, char *, s32);
s32 func_01EF6F04(u8 *p, u8 *q) {
    u8 *a = *(u8 **)(*(u8 **)(p + 128) + 4);
    u8 *b = (u8 *)func_01EEE12C();
    u8 *c;
    if (!*(s32 *)p)
        func_01F0C090(D_0019CD58, 123);
    if (!a)
        func_01F0C090(D_0019CD58, 124);
    if (!q)
        func_01F0C090(D_0019CD58, 125);
    if (*(s32 *)(p + 180) == -1)
        func_01F0C090(D_0019CD58, 130);
    if (!*(char **)(p + 184))
        func_01F0C090(D_0019CD58, 136);
    if (!*(s32 *)(b + 36)) {
        if ((*(s32(**)(u8 *, s32, u16))(*(u8 **)(a + 216) + 12))(a, 17, (u16) * (s32 *)(p + 180))) {
            switch (*(s32 *)(p + 180)) {
            case 512:
            case 256:
                break;
            case 16:
                func_01EEF814(b, 1, p);
                break;
            case 64:
                func_01EEF814(b, 0, p);
                break;
            case 128:
                func_01EEF814(b, 2, p);
                break;
            case 32:
                func_01EEF814(b, 3, p);
                break;
            case 4:
                func_01EEF814(b, 6, p);
                break;
            case 1:
                func_01EEF814(b, 7, p);
                break;
            case 8:
                func_01EEF814(b, 4, p);
                break;
            case 2:
                func_01EEF814(b, 5, p);
                break;
            }
            if (!*(s32 *)(q + 0x5B10)) {
                if (func_0011AB04(*(char **)(p + 184))) {
                    func_01EE68FC(q, *(char **)(p + 184), *(s32 *)(p + 188));
                    c = (u8 *)func_01EEE39C();
                    (*(void (**)(u8 *, s32, char *))(*(u8 **)c + 12))(c, 1, D_0019CD70);
                }
                return 0;
            }
        }
    }
    return 1;
}
