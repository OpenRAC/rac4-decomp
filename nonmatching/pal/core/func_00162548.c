/* Not matched: PAL SCES_532.85.
 * BYTES 10/344 (6 words differ).
 * Only words 0x58-0x6C differ: retail loads D_0021DF60 into $v0 and the -1 into $v1; ours uses
 * $v1 and $a0 (the lw of s4 is scheduled first). Statement and declaration order do not change it.
 * Reproduce: python3 tools/check_func.py --version pal func_00162548 nonmatching/pal/core/func_00162548.c --diff
 */
#include "common.h"

extern void *func_0011A370(void *dst, void *src, s32 n);
extern s32 func_00161638(s32 arg0, s32 arg1);
extern s32 func_00161970(void);
extern s32 func_00162CA0(void *request, s32 param_a, s32 param_b, s32 param_c);

extern u8 D_00172160[];
extern s32 D_0021DF60[];
extern s32 D_002120D8[];
extern u8 D_0021B2B0[];
s32 D_0021E0D4 = 0;
s32 D_0021E0A4 = 0;
s32 D_0021E09C = 0;

/* Receive callback: buffers up to 0x20 bytes of messages, then copies them to arg0[1]. */
void func_00162548(s32 *arg0) {
    s32 n;
    s32 dst;
    s32 len;
    s32 msg;
    s32 pos;
    s16 status;

    if (arg0 == NULL) {
        return;
    }
    if (D_00172160[0x265] == 0) {
        return;
    }
    arg0[3] = 0;
    arg0[0] = D_002120D8[0];
    if (arg0[0] == 1) {
        dst = arg0[1];
        n = D_0021DF60[0] == 0x1E;
        pos = D_0021E0D4;
        while (n != -1 && pos < 0x20) {
            status = 0;
            msg = func_00161970();
            if (msg != 0) {
                len = func_00162CA0((void *)D_0021E0A4, msg, D_0021E0D4 + (s32)D_0021B2B0, (s32)&status);
                D_0021E09C = status;
                if (status != 0) {
                    D_0021E0D4 += len;
                }
            }
            n--;
            pos = D_0021E0D4;
        }
        if (pos < 0x20) {
            D_00172160[0x225] = 1;
            return;
        }
        func_0011A370((void *)dst, D_0021B2B0, pos);
        arg0[3] = D_0021E0D4;
        D_00172160[0x225] = 1;
        D_0021E0D4 = 0;
    } else {
        arg0[3] = func_00161638(arg0[1], arg0[2]);
    }
}
