/* PAL SCES_532.85 near miss.
 * SIZE 436/432. Hoisting the callback queue address widens the saved-register frame.
 * Reproduce: python3 tools/check_func.py --version pal func_L02_004007F8 nonmatching/pal/l02_catacrom_graveyard/func_L02_004007F8.c --diff
 */
#include "common.h"

extern s32 D_0021DE3C[];
extern u8 D_0022261C[];
extern void func_L02_004009A8(void);
extern void func_L01_00516098(u8 *moby);
extern void func_00449A28(u8 *slot, void (*cb)(void), u8 *moby);
extern f32 func_00472EB8(f32 low, f32 high);

char D_00220F30[4] = {0x62, 0x70, 0x64, 0};
char D_00220F34[4] = {0, 0, 0, 0};
char D_00220F38[4] = {0x66, 0x64, 0x64, 0};
char D_00220F40[8] = {0x66, 0x70, 0x64, 0, 0, 0, 0, 0};
char D_00220F50[8] = {0x62, 0, 0, 0, 0, 0, 0, 0};
char D_00220F60[8] = {0, 0, 0, 0, 0, 0, 0, 0};

/* First visit fills the child block from the .lit name slots, then wraps two phases. */
void func_L02_004007F8(u8 *moby) {
    u8 *obj;
    f32 *phase;
    f32 *accum;
    s32 i;
    u16 flags;

    obj = *(u8 **)(moby + 0xAC);
    if (*(u8 *)(moby + 0x20) == 0) {
        *(u8 *)(moby + 0x20) = 1;
        *(s32 *)(obj + 0x14) = (s32)D_00220F40;
        *(s32 *)(obj + 0x10) = (s32)D_00220F50;
        *(s32 *)(obj + 0x0C) = 4;
        *(s32 *)(obj + 0x04) = *(s32 *)D_00220F30;
        *(s32 *)(obj + 0x18) = *(s32 *)D_00220F34;
        *(s32 *)(obj + 0x08) = (s32)D_00220F60;
        *(s32 *)(obj + 0x1C) = *(s32 *)D_00220F38;
        *(s32 *)obj = 0;
        *(s32 *)(obj + 0x20) = *(s32 *)D_00220F34;
        phase = (f32 *)(obj + 0x30);
        i = 1;
        do {
            *phase = func_00472EB8(0.01f, 0.14f);
            phase += 1;
        } while (--i >= 0);
    }
    flags = *(u16 *)(moby + 0x34);
    if (D_0021DE3C[0] == 2) {
        *(u8 *)(moby + 0x31) = 0;
        flags |= 1;
    } else {
        *(u8 *)(moby + 0x31) = 1;
        flags = (u16)(flags & 0xFFFE);
    }
    *(u16 *)(moby + 0x34) = flags;
    func_L01_00516098(moby);
    if (*(u8 *)(moby + 0x31) != 0) {
        func_00449A28(D_0022261C, func_L02_004009A8, moby);
    }
    phase = (f32 *)(obj + 0x30);
    accum = (f32 *)(obj + 0x38);
    i = 1;
    do {
        f32 x;
        f32 y;
        f32 t;

        x = *phase;
        y = *accum;
        t = y + (x * 0.6743f + (x * 0.4366f) * x - ((x * 0.1099f) * x) * x);
        *accum = t;
        if (t > 1.0f) {
            *accum = t - 1.0f;
        }
        phase += 1;
        accum += 1;
    } while (--i >= 0);
}
