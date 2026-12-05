/* PAL SCES_532.85 near miss.
 * SIZE 120/132. The compiler emits two scalar loads in place of the retail packed vector load and lane extraction.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004B5A80 nonmatching/pal/l01_dreadzone_station/func_L01_004B5A80.c --diff
 */
#include "common.h"

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec;

extern u8 D_L01_0024B180[];
extern u8 D_L01_0024B0A0[];
extern void func_L01_00576778(void *dst, f32 x, f32 y, f32 scale);
extern void func_L01_00575728(f32 value, void *dst, void *table, void *arg1);

/* Mark the station vars and pass this object's position into the two updates. */
void func_L01_004B5A80(u8 *obj, void *arg1)
{
    u8 *vars;
    Vec *pos;

    vars = *(u8 **)(obj + 0xAC);
    pos = (Vec *)(obj + 0x10);
    vars[0x482] = 1;
    func_L01_00576778(D_L01_0024B180, pos->x, pos->y, 2.5f);
    func_L01_00575728(*(f32 *)(obj + 0x18), D_L01_0024B180, D_L01_0024B0A0, arg1);
}
