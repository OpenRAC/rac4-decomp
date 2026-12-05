/* PAL SCES_532.85 near miss.
 * SIZE 236/244. The redundant branch-likely block after the state comparison is missing.
 * Reproduce: python3 tools/check_func.py --version pal func_L05_004D2168 nonmatching/pal/l05_dark_cathedral/func_L05_004D2168.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_L05_004D2C58(void);
extern void func_00474368(u8 *, s32, s32);
extern s32 func_L05_004D2458(u8 *, s32, u128 *, u128 *, f32 *);
extern void func_L05_004D2260(u8 *, u128, u128, f32);
extern void func_L00_0068ADA8(u8 *, u128, u128, f32);
extern void func_00449A28(void *, void (*)(void *), void *);
extern void *D_0022299C;
extern void func_L05_004D2578(void *);

/* State 0 arms the moby; state 1 emits four shots and queues func_L05_004D2578. */
void func_L05_004D2168(u8 *arg0) {
    s32 state;
    s32 i;
    u128 pos;
    u128 dir;
    f32 scale;

    state = arg0[0x20];
    if (state == 1) {
        for (i = 0; i < 4; i++) {
            if (func_L05_004D2458(arg0, i, &pos, &dir, &scale) != 0) {
                func_L05_004D2260(arg0, pos, dir, scale);
                func_L00_0068ADA8(arg0, pos, dir, scale);
            }
        }
        func_00449A28(&D_0022299C, func_L05_004D2578, arg0);
    } else if (state < 2) {
        func_L05_004D2C58();
        func_00474368(arg0, 1, -1);
    }
}
