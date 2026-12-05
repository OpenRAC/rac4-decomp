/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_connection.h"

extern s32 D_00499704[];
extern PalMenuConnectionMethods D_00466BE0;
extern PalMenuConnectionMethods *func_L00_004FE758(void);
extern s32 func_L00_005026A8(void *object);
extern void *func_L00_00502520(s32 type);

PalMenuConnectionMethods *func_L00_00502550(void)
{
    if (D_00499704[0] != 0) {
        D_00499704[0] = 0;
        D_00466BE0 = *func_L00_004FE758();
        D_00466BE0.f14 = func_L00_005026A8;
        D_00466BE0.f4C = func_L00_00502520;
    }
    return &D_00466BE0;
}

void *func_L00_00502520(s32 type)
{
    if (type == 0x300) {
        return func_L00_00502550();
    }
    return NULL;
}
