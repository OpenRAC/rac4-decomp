/* PAL SCES_532.85 near miss. BYTES 53/444 (24 words differ).
 * First differing words at +0x84, +0x88, +0x8C, +0x90.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_L02_00401080 nonmatching/pal/l02_catacrom_graveyard/func_L02_00401080.c --diff
 */
#include "vu0.h"

typedef struct {
    u8 pad[60];
    u8 *owner;
} Slot;
extern Slot D_L02_0023F040[];
extern s32 func_004756A8(u8 *, s32, s32);
extern vu0_q func_L01_005A32E0(u8 *, vu0_q, f32, f32, f32);
extern vu0_q D_L02_002226D0;
extern void func_L02_00554A30(u8 *, vu0_q, vu0_q, s32, s32, s32, vu0_q, s32, f32, f32, f32, f32, f32);
extern void func_L00_005F32B0(u8 *);
extern void func_004E2EF0(s32, s32, u8 *);
extern s32 func_0046C6B0(u8 *);

void func_L02_00401080(u8 *arg0) {
    s32 ok;
    vu0_q v[1], in;
    if (arg0[44] == 255 || ((Slot *)((arg0[44] << 6) + (u8 *)D_L02_0023F040))->owner != arg0)
        ok = 0;
    else
        ok = func_004756A8(arg0, 0xFFFFFFF, 0);
    in = *v;
    if (!ok)
        return;
    *v = func_L01_005A32E0(arg0, in, *(f32 *)(arg0 + 112) * 6.0f, 0.0f, *(f32 *)(arg0 + 112) * -23.0f);
    func_L02_00554A30(arg0, *v, D_L02_002226D0, 0, 0, 0, D_L02_002226D0, 8, 3.0f, *(f32 *)(arg0 + 112) * 1.5f,
                      1.0f, 1.0f, 2.0f);
    *v = func_L01_005A32E0(arg0, *v, -*(f32 *)(arg0 + 112) * 6.0f, 0.0f, *(f32 *)(arg0 + 112) * -23.0f);
    func_L02_00554A30(arg0, *v, D_L02_002226D0, 0, 0, 0, D_L02_002226D0, 8, 3.0f, *(f32 *)(arg0 + 112) * 1.5f,
                      1.0f, 1.0f, 2.0f);
    func_L00_005F32B0(arg0);
    func_004E2EF0(0, 0, arg0);
    func_0046C6B0(arg0);
}
