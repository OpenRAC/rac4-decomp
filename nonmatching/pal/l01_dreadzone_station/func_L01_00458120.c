/* PAL SCES_532.85 near miss.
 * SIZE 164/180. The compiler uses scalar field reads instead of the retail packed vector loads and lane extraction.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00458120 nonmatching/pal/l01_dreadzone_station/func_L01_00458120.c --diff
 */
#include "common.h"

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec;

extern void *func_L00_005424A8(void);
extern f32 func_00454208(f32 x, f32 y);
extern f32 func_00454370(f32 angle, f32 current);

/* Accept other when it is this object's slot and the bearing is under one degree. */
s32 func_L01_00458120(u8 *obj, void *other, s32 flag)
{
    void *slot;
    void *base;
    Vec *a;
    Vec *b;
    f32 angle;

    slot = *(void **)(obj + 0x19FC);
    if (slot == NULL || slot != other) {
        return 0;
    }
    if (flag == 0) {
        return 1;
    }
    base = obj;
    if (obj == NULL) {
        base = func_L00_005424A8();
    }
    a = (Vec *)((u8 *)slot + 0x10);
    b = (Vec *)((u8 *)base + 0xA0);
    angle = func_00454370(func_00454208(a->x - b->x, a->y - b->y), *(f32 *)(obj + 0xB8));
    if (__builtin_fabsf(angle) < 0.017453292f) {
        return 1;
    }
    return 0;
}
