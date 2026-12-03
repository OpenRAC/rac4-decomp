#include "battledome_effect_slot.h"

/* Clear one slot in the effect table. */
void func_L41_0040DC70(s32 arg0) {
    D_375CD0[arg0].flag = 0;
    D_375CD0[arg0].at4.bits = 0;
    D_375CD0[arg0].at8.bits = 0;
}
