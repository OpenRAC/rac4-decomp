#include "common.h"
#include "pal/display_00206AC0.h"
#include "names/pal/resident_data.h"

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

/* Takes the display size for the screen effects, clears four effect settings and continues the
   effect setup. */
void func_004FAB48(void)
{
    D_0021DF5C = display_settings.width;
    D_0021DF60 = display_settings.height;
    D_00328A40.f8 = 0;
    D_00328A40.fC = 0;
    D_00328A40.f10 = 0;
    D_00328A40.f14 = 0;
    func_004FAB98();
}
