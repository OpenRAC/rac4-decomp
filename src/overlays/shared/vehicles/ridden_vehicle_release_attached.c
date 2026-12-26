#include "common.h"
#include "names/levels.h"
s32 walker_remove_shield(s32);                         /* extern */

/* Releases the moby attached at pvars+0x2F4, if any, and clears the link. */
void ridden_vehicle_release_attached(void *moby) {
    s32 attached;
    void *vars;

    vars = (*(void **)((u8 *)(moby) + 0xAC));
    attached = (*(s32 *)((u8 *)(vars) + 0x2F4));
    if (attached != 0) {
        walker_remove_shield(attached);
        (*(s32 *)((u8 *)(vars) + 0x2F4)) = 0;
    }
}
