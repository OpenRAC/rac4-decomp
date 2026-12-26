#include "common.h"
#include "names/levels.h"

void func_L00_005DD4A0(s32);

/* Deletes the two flame mobys held at pvars +0x2F0 and clears the handles. */
void hover_vehicle_delete_flames(u8 *moby, u8 *pvars) {
    s32 i;
    s32 *flame = (s32 *)(pvars + 0x2F0);
    for (i = 1; i >= 0; i--, flame++) {
        s32 value = *flame;
        if (value != 0) {
            func_L00_005DD4A0(value);
            *flame = 0;
        }
    }
}
