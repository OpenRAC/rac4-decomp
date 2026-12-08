#include "common.h"

typedef struct {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;

extern Display D_00206A40;
extern s32 D_00221270;
extern void func_0044DE80(s32, s32, s32, s32);
extern void func_00449E98(s32, s32, s32, s32, u64);

void func_00425570(void)
{
    func_0044DE80((s32)&D_00221270, 0x42, 0x48, 0);
    func_00449E98(0, D_00206A40.height, 0, D_00206A40.width, (s32)0x80808080);
}
