/* cflags: -mno-split-addresses */
/* PAL SIZE ours 548 / disc 552. The effect call schedule matches.
 * The later null branch and delay slot still differ. Reproduce with:
 * python3 tools/check_func.py --version pal func_L05_004F3F58 nonmatching/pal/l05_dark_cathedral/func_L05_004F3F58.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 func_L05_004F4FB0(u8 *);
extern f32 func_00489510(u8 *);
extern void func_L00_005EAF80(u8 *, f32, s32, s32, u128);
extern s32 func_L01_005B2560(u8 *);
extern void func_00477AD0(u8 *, s32);
extern void func_004E2F98(s32, s32, u8 *, s32);
extern s32 func_0041B550(u128, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u128);
extern u128 D_00222A50;
extern void func_L05_004F4230(u8 *);
extern void func_L00_00621600(u8 *, s32, s32);
extern void func_L01_005A5EB0(u8 *);
extern u128 func_00475FC0(u128, u128, f32);

/* Per-frame cathedral update: skips a finished object, then either spawns the burst or eases a saved sample. */
void func_L05_004F3F58(u8 *obj) {
    u8 *vars;
    u8 *src;
    u64 gate;

    if (func_L05_004F4FB0(obj) != 0) {
        return;
    }
    vars = *(u8 **)(obj + 0xAC);
    if (func_00489510(obj) == 0.0f) {
        func_L00_005EAF80(obj, (f32)*(s32 *)(vars + 0x284), *(s32 *)(vars + 0x298), 0x800, 0);
    }
    func_L01_005B2560(obj);
    func_00477AD0(obj, 0);
    gate = *(u32 *)(vars + 0x3A0);
    if (gate == 0x10001) {
        func_004E2F98(1, 0, obj, 0x2125);
    }
    if (*(f32 *)(vars + 0x280) <= 0.0f) {
        func_0041B550(*(u128 *)(*(u8 **)(vars + 0x450) + 0x10), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2,
            1.0f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
            0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222A50);
        func_004E2F98(2, 0, obj, 0x2125);
        func_L05_004F4230(obj);
    } else {
        func_L00_00621600(obj, 5, -1);
        func_L01_005A5EB0(obj);
        src = *(u8 **)(vars + 0x470);
        if (vars[0x47D] == 0) {
            if (src == NULL) {
                return;
            }
            *(u128 *)(vars + 0x440) = *(u128 *)(src + 0x440);
            vars[0x47D] = 1;
        } else {
            if (src == NULL) {
                return;
            }
            *(u128 *)(vars + 0x440) = func_00475FC0(*(u128 *)(src + 0x440), *(u128 *)(vars + 0x440), 0.88f);
        }
    }
}
