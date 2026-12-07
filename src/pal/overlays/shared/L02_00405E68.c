#include "common.h"

extern void func_L01_00516098(void *);
extern u8 D_0039D730[];
extern u8 D_0039D748[];
extern u8 D_0039D760[];

s32 D_00220FA8 = 0;
s32 D_00220FAC = 0;
s32 D_00220FB0 = 0;

// On first use fills the object's data block with its tables and parameters, then runs the common update.
void func_L02_00405E68(u8 *o)
{
    u8 *d = *(u8 **)(o + 0xAC);

    if (o[0x20] == 0) {
        o[0x20] = 1;
        *(void **)(d + 0x14) = D_0039D730;
        *(void **)(d + 0x10) = D_0039D748;
        *(s32 *)(d + 0xC) = 0;
        *(s32 *)(d + 0x4) = D_00220FA8;
        *(s32 *)(d + 0x18) = D_00220FAC;
        *(s32 *)(d + 0x1C) = D_00220FB0;
        *(void **)(d + 0x8) = D_0039D760;
        *(s32 *)(d + 0x0) = 0;
        *(s32 *)(d + 0x20) = D_00220FAC;
    }
    func_L01_00516098(o);
}
