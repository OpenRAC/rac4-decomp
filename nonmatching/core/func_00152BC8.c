/* cflags: @ee296 -O2 -G0 */
/*
 * Masked match, 244 bytes. NTSC-U relocations pass. PAL still needs
 * D_001A4148 mapped to 0x001A41C8; reconcile the adjacent D_0016F8DC
 * declarations.
 * Check: python3 tools/check_func.py --version us func_00152BC8 nonmatching/core/func_00152BC8.c --diff
 */
#include "common.h"
extern s32 func_0011D5D8(const char *fmt, ...);
extern s32 func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012A718();
typedef struct { s32 f0; char _p4[8]; s32 fC; char f10; char f11; } G;
extern G *D_0016F8DC;
extern s32 D_0016F8E4[];
extern char D_001A4148[];
extern s32 D_1B9300[];

s32 func_00152BC8(s32 arg0, s32 arg1, s32 arg2) {
    s32 r;
    G *p;
    u8 first = arg1;
    u8 second = arg2;
    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    func_00126BE0(D_0016F8E4[0]);
    p = D_0016F8DC;
    D_0016F8DC->f10 = first;
    p->fC = arg0;
    D_0016F8DC->f11 = second;
    if (func_0012A718(D_1B9300, 0xD, 0, D_0016F8DC, 0x20, D_0016F8DC, 0x20, 0, 0) == 0) {
        r = D_0016F8DC->f0;
        func_00126BC0(D_0016F8E4[0]);
        return r;
    }
    func_0011D5D8(D_001A4148);
    func_00126BC0(D_0016F8E4[0]);
    return 0x80000000;
}
