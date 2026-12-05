#include "common.h"

typedef struct Obj {
    u8 pad0[0x1C8];
    u8 f1C8[0x28];
    f32 f1F0;
    f32 f1F4;
} Obj;

extern void func_00476A38(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
extern f32 D_0039AE70[];

s32 func_L02_004C73C0(void *arg0, Obj *arg1)
{
    func_00476A38(arg1->f1C8, 0.0f, 0.0020943952f, 0.0020943952f, 0.17453294f);
    D_0039AE70[12] = 0.0f;
    D_0039AE70[13] = 0.0f;
    D_0039AE70[14] = 0.0f;
    D_0039AE70[15] = 0.0f;
    D_0039AE70[16] = 0.0f;
    D_0039AE70[17] = 0.0f;
    arg1->f1F0 = 0.0f;
    arg1->f1F4 = 0.0f;
    return 0;
}
