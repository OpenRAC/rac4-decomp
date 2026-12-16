/* PAL SCES_532.85 near miss. BYTES 10/168 (5 words differ).
 * First differing words at +0x40, +0x4C, +0x50, +0x54.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L13_004DE878 nonmatching/pal/l13_maraxus_prison/func_L13_004DE878.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_00474368(u8 *, s32, s32);
extern void func_00470FD0(u8 *);
extern u8 *D_00222A20;

s32 func_L13_004DE878(u8 *arg0) {
    u8 *vars;
    s32 index;
    u8 *rec;
    f32 height;

    vars = *(u8 **)(arg0 + 0xAC);
    func_00474368(arg0, 1, -1);
    *(s16 *)(arg0 + 0x6E) = -1;
    index = *(s32 *)(vars + 0xC);
    if (index != 0 && *(s32 *)(vars + 0x10) != 0) {
        rec = D_00222A20 + index * 128;
        height = *(f32 *)(rec + 0x38);
        *(u128 *)(arg0 + 0x10) = *(u128 *)(rec + 0x30);
        *(f32 *)(vars + 0x24) = *(f32 *)(D_00222A20 + *(s32 *)(vars + 0x10) * 128 + 0x38) - height;
        func_00470FD0(arg0);
        *(u8 *)(arg0 + 0x31) = 0;
        *(u16 *)(arg0 + 0x34) |= 0x105;
    }
    return 1;
}
