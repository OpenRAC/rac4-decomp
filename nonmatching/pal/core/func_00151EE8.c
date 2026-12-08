/* cflags: @ee296 -O2 -G0 */
/* Not matched: PAL SCES_532.85.
 * BYTES 13/368 (5 words differ).
 * Retail loads *arg3 for the rounded size argument ($t2) before reloading D_0016F8DC[0]
 * into $a3; ours does the reverse (scheduling only).
 * Reproduce: python3 tools/check_func.py --version pal func_00151EE8 nonmatching/pal/core/func_00151EE8.c --diff
 */
#include "common.h"

extern void *func_0011A370(u8 *, u8 *, s32);
extern s32 func_0011D5D8(const char *fmt, ...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012A718();
extern s32 D_0016F8D4[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 f13;
    s32 f14[3];
    s32 f20;
    s32 f24[3];
    u8 f30[1];
} Req;

extern Req *D_0016F8DC[];
extern s32 D_0016F8E4[];
extern char D_001A3EA8[];
extern char D_001A3ED0[];
extern char D_001A3F00[];
extern s32 D_1B9300[];

/* Sends request 8 through the shared buffer at D_0016F8DC and copies the reply into arg2. */
s32 func_00151EE8(s32 arg0, s32 arg1, u8 *arg2, s32 *arg3) {
    Req *p;
    s32 temp_s0;

    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    if (arg2 == NULL) {
        func_0011D5D8(D_001A3EA8);
        return 0x80000004;
    }
    if ((arg3 == NULL) || (D_0016F8D4[0] < *arg3)) {
        func_0011D5D8(D_001A3ED0);
        return 0x80000004;
    }
    func_00126BE0(D_0016F8E4[0]);
    p = D_0016F8DC[0];
    p->fC = arg0;
    p->f20 = *arg3;
    p->f12 = arg1;
    if (func_0012A718(D_1B9300, 8, 0, D_0016F8DC[0], 0x30,
                      D_0016F8DC[0], ((*arg3 + 0x3F) >> 4) << 4, 0, 0) == 0) {
        temp_s0 = D_0016F8DC[0]->f0;
        func_0011A370(arg2, D_0016F8DC[0]->f30, D_0016F8DC[0]->f20);
        *arg3 = D_0016F8DC[0]->f20;
        func_00126BC0(D_0016F8E4[0]);
        return temp_s0;
    }
    *arg3 = 0;
    func_0011D5D8(D_001A3F00);
    func_00126BC0(D_0016F8E4[0]);
    return 0x80000000;
}
