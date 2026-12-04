/* cflags: -mno-split-addresses */
/* PAL near miss.
 * SIZE ours 256 / retail 248. Initializing the vector avoids an
 * indeterminate W input to the point helper and changes code generation.
 * Reproduce with:
 * python3 tools/check_func.py --version pal func_L06_004212A0 nonmatching/pal/l06_temple_of_shaar/func_L06_004212A0.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern u128 func_L01_005A32E0(u8 *, u128, f32, f32, f32);
extern void func_L06_00420E80(u8 *);
extern u128 D_002224D0;
extern void func_0047BC58(void *, s32, u128, f32, f32, f32, f32, u8, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_L00_005F32B0(u8 *);
extern s16 func_004E2EF0(s32, s32, u8 *);
extern void func_0046C6B0(u8 *);

// Spawn setup from the level vtable: mark bytes at +0x30/+0x32, take one scaled point, then
// run func_L06_00420E80, func_0047BC58 on D_002224D0, func_L00_005F32B0, func_004E2EF0 and func_0046C6B0.
void func_L06_004212A0(u8 *moby) {
    u128 pos[1] = {0};
    f32 scale = *(f32 *)(moby + 0x70);

    moby[0x30] = 0x20;
    *(s16 *)(moby + 0x32) = 0x20;
    pos[0] = func_L01_005A32E0(moby, pos[0], scale * 0.0f, scale * 7.0f, scale * 22.0f);
    func_L06_00420E80(moby);
    func_0047BC58(moby, 0xE, D_002224D0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
    func_L00_005F32B0(moby);
    func_004E2EF0(0, 0, moby);
    func_0046C6B0(moby);
}
