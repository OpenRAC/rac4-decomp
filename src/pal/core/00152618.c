/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 w[83];
} Info14C;

extern s32 func_0011D5D8(const char *fmt, ...);
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_0012A718();
extern s32 *D_0016F8DC[];
extern s32 D_0016F8E4[];
extern char D_001A3D80[];
extern char D_001A3DB8[];
extern s32 D_1B9300[];

/* Sends request 1 through the shared buffer at D_0016F8DC and copies the 0x14C-byte reply into arg1. */
s32 func_00152618__pal(s32 arg0, Info14C *arg1) {
    s32 ret;

    if (D_0016F8E4[0] == -1) {
        return 0x8000000A;
    }
    if (arg1 == NULL) {
        func_0011D5D8(D_001A3D80);
        return 0x80000004;
    }
    func_00126BE0(D_0016F8E4[0]);
    D_0016F8DC[0][2] = arg0;
    if (func_0012A718(D_1B9300, 1, 0, D_0016F8DC[0], 0x20, D_0016F8DC[0], 0x170, 0, 0) == 0) {
        ret = D_0016F8DC[0][0];
        *arg1 = *(Info14C *)(D_0016F8DC[0] + 8);
        func_00126BC0(D_0016F8E4[0]);
        return ret;
    }
    func_0011D5D8(D_001A3DB8);
    func_00126BC0(D_0016F8E4[0]);
    return 0x80000000;
}
