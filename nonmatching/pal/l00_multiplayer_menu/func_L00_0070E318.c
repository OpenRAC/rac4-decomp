/* Not matching yet: SIZE ours 180 / disc 188. Builds seven entries. Has one fewer saved register and schedules the inner loop differently. */
/* Reproduce with python tools/check_func.py --version pal func_L00_0070E318 nonmatching/pal/l00_multiplayer_menu/func_L00_0070E318.c --diff */
#include "common.h"

extern s32 D_L00_004D7888[7], D_L00_003F3D58[7];
extern u8 D_L00_00220AF2;
extern s32 func_L00_00709318(s32, s32, s32);
extern void func_L00_00709378(s32, s32);

void func_L00_0070E318(void) {
    s32 i;
    s32 slot;
    for (i = 0; i < 7; i++) {
        s32 *row = &D_L00_003F3D58[i];
        *row = func_L00_00709318(D_L00_004D7888[i], 0, 0);
        for (slot = 0; slot < 2; slot++) {
            func_L00_00709378(*row, slot);
        }
    }
    D_L00_00220AF2 = 1;
}
