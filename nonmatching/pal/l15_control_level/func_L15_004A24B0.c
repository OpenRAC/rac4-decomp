/* PAL SCES_532.85 near miss.
 * BYTES 3/116. Three words differ because the private-state pointer lands in a0 rather than a1.
 * Reproduce: python3 tools/check_func.py --version pal func_L15_004A24B0 nonmatching/pal/l15_control_level/func_L15_004A24B0.c --diff
 */
#include "common.h"

extern void func_L00_006FA3F0(void);
extern void func_00474368(u8 *, s32, s32);

u8 *D_00221C38 = 0;

/* Publish the object, clear byte 0x31, set bit 0 of halfword 0x34, and scale state half 0x74 by 50 into word 0x70. */
void func_L15_004A24B0(u8 *obj) {
    u8 *state;

    state = *(u8 **)(obj + 0xAC);
    D_00221C38 = obj;
    obj[0x31] = 0;
    *(u16 *)(obj + 0x34) |= 1;
    *(s32 *)(state + 0x70) = (s32)((f32)*(s16 *)(state + 0x74) * 50.0f);
    func_L00_006FA3F0();
    func_00474368(obj, 1, -1);
}
