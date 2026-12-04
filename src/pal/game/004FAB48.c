#include "common.h"
#include "pal/display_00206AC0.h"

typedef struct {
    char pad[0x8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Config;

extern s32 D_0021DF60;
extern s32 D_0021DF5C;
extern Config D_00328A40;
extern void func_004FAB98(void);

void func_004FAB48(void)
{
    D_0021DF5C = D_00206AC0.width;
    D_0021DF60 = D_00206AC0.height;
    D_00328A40.f8 = 0;
    D_00328A40.fC = 0;
    D_00328A40.f10 = 0;
    D_00328A40.f14 = 0;
    func_004FAB98();
}
