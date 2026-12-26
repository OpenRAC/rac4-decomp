#include "common.h"
#include "names/levels.h"
s32 walker_remove_shield(s32);                     /* extern */

/* Deletes the walker base held in the private data, if any, and clears the link. */
void turret_delete_walker(void *moby) {
    s32 walker;
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    walker = (*(s32 *)((u8 *)(vars) + 0x228));
    if (walker != 0) {
        walker_remove_shield(walker);
        (*(s32 *)((u8 *)(vars) + 0x228)) = 0;
    }
}
