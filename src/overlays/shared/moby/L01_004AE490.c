#include "common.h"
/* If the moby linked at 0xB8 has mode flag 1 set, sets flags 0x41 on this moby. */
void func_L01_004AE490(void *moby) {
    void *parent;

    parent = (*(void **)((u8 *)(moby) + 0xB8));
    if ((parent != NULL) && ((*(u16 *)((u8 *)(parent) + 0x34)) & 1)) {
        (*(u16 *)((u8 *)(moby) + 0x34)) = (u16) ((*(u16 *)((u8 *)(moby) + 0x34)) | 0x41);
    }
}
