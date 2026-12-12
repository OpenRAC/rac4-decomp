#include "common.h"

extern s32 D_L00_004D7888[7];
extern s32 D_L00_003F3D58[7];
u8 D_L00_00220AF2 = 0;
extern s32 func_L00_00709318(s32, s32, s32);
extern void func_L00_00709378(s32, s32);

/* Register seven menu entries and enable both slots of each entry. */
void func_L00_0070E318(void)
{
    s32 i;
    s32 slot;

    for (i = 0; i < 7; i++) {
        s32 value = func_L00_00709318(D_L00_004D7888[i], 0, 0);
        s32 *row = &D_L00_003F3D58[i];

        *row = value;
        for (slot = 0; slot < 2; slot++) {
            func_L00_00709378(D_L00_003F3D58[i], slot);
        }
    }
    D_L00_00220AF2 = 1;
}
