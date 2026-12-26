#include "common.h"
#include "names/levels.h"
/* If the moby linked at 0xB8 has mode flag 1 set, sets flags 0x41 on this moby. */
void moby_hide_with_parent(void *moby) {
    void *parent;

    parent = (*(void **)((u8 *)(moby) + 0xB8));
    if ((parent != NULL) && ((*(u16 *)((u8 *)(parent) + 0x34)) & 1)) {
        (*(u16 *)((u8 *)(moby) + 0x34)) = (u16) ((*(u16 *)((u8 *)(moby) + 0x34)) | 0x41);
    }
}
