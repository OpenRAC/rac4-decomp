#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void *local_hero_get(s32 arg0);

extern s32 *hero_count_ptr;
s32 D_0021FB30 = 0;
s32 D_0021FB38[2] = { 0 };
s32 D_0021FB48[2] = { 0 };

/* Update controller button auto-repeat timers and emit repeated presses. */
void func_004D3528(void)
{
    s32 i;
    u8 *obj;
    u8 *pad;

    for (i = 0; i < *hero_count_ptr; i++) {
        obj = (u8 *)local_hero_get(i);
        pad = *(u8 **)(obj + 0x2F00);
        if (pad != 0) {
            if (D_0021FB48[i] == *(s32 *)(pad + 0x1C0) && D_0021FB48[i] != 0) {
                D_0021FB38[i]--;
                if (D_0021FB38[i] <= 0) {
                    D_0021FB38[i] = 5;
                    *(s32 *)(pad + 0x1C4) = *(s32 *)(pad + 0x1C0) & D_0021FB30;
                }
            } else {
                D_0021FB38[i] = 0x14;
            }
            D_0021FB48[i] = *(s32 *)(pad + 0x1C0);
        }
    }
}
