#include "common.h"
typedef struct Display {
    u8 fields[0x150];
    s16 width;
    s16 height;
} Display;
extern Display D_00206A40;

typedef struct {
    char pad[0x8];
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Config;

extern s32 D_0021DED8;
extern s32 D_0021DED4;
extern Config D_00328A40;
extern void func_004F9B18(void);

void func_004F9AC8(void)
{
    D_0021DED4 = D_00206A40.width;
    D_0021DED8 = D_00206A40.height;
    D_00328A40.f8 = 0;
    D_00328A40.fC = 0;
    D_00328A40.f10 = 0;
    D_00328A40.f14 = 0;
    func_004F9B18();
}
