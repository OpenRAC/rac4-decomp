#include "common.h"
#include "names/levels.h"
extern void lift_sync_linked_parts(void);
extern void moby_set_state_level(u8 *, s32, s32);
/* Initializes a lift: clears its speed, direction and pulse angle, marks it as having no sound,
   and places its attached parts. */
void lift_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    *(s32 *)(vars + 0xB0) = 0;
    vars[0xBC] = 0;
    *(s32 *)(vars + 0xB8) = 0;
    *(s32 *)(vars + 0xB4) = -1;
    lift_sync_linked_parts();
    moby_set_state_level(moby, 4, 1);
    vars[0xBD] = 1;
}
