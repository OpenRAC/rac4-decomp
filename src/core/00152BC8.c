/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0011D5D8(const char *fmt,...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012A718();

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 f11;
} Type1;

extern Type1 *D_0016F8DC;
extern s32 D_0016F8E4[];
extern char D_001A4148[];
extern char D_1B9300[];

/* Sends request 13 with arg0, arg1, and arg2 through the shared buffer and returns its result word. */
s32 func_00152BC8(s32 arg0, u8 arg1, u8 arg2) {
    s32 r;
    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    func_00126BE0(D_0016F8E4[0]);
    D_0016F8DC->fC = arg0;
    D_0016F8DC->f10 = arg1;
    D_0016F8DC->f11 = arg2;
    if (func_0012A718(D_1B9300, 0xD, 0, D_0016F8DC, 0x20, D_0016F8DC, 0x20, 0, 0) == 0) {
        r = D_0016F8DC->f0;
        func_00126BC0(D_0016F8E4[0]);
        return r;
    }
    func_0011D5D8(D_001A4148);
    func_00126BC0(D_0016F8E4[0]);
    return 0x80000000;
}
