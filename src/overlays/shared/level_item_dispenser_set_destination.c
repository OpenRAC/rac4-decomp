#include "common.h"
#include "names/levels.h"

extern u8 *func_00516F88(void);
extern void moby_change_state_level(u8 *object, s32 new_state, s32 param);

/* Stores three bytes in the pvars of the moby given by func_00516F88, if there is one, and puts
   it in state 3. */
void level_item_dispenser_set_destination(s32 a0, s32 a1, s32 a2) {
    u8 *v1;

    if (func_00516F88() != NULL) {
        v1 = *(u8 **)(func_00516F88() + 0xAC);
        v1[0x28] = a0;
        v1[0x29] = a1;
        v1[0x2A] = a2;
        moby_change_state_level(func_00516F88(), 3, -1);
    }
}
