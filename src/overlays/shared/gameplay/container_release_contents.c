#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60A0(s32);
extern void container_spawn_item(void *, s32);

/* Clears flag 0x80 at pvar 0x182 and, if other bits remain, spawns the items at pvar 0x184 and
   0x188: with two different slots filled, one of them or both at random. */
void container_release_contents(void *moby) {
    char *pvars = *(char **)((char *)moby + 0xAC);
    u16 flags;
    s32 a;
    s32 b;

    flags = *(u16 *)(pvars + 0x182) & 0xFF7F;
    *(u16 *)(pvars + 0x182) = flags;
    if (flags == 0)
        return;
    a = *(s32 *)(pvars + 0x184);
    b = *(s32 *)(pvars + 0x188);
    if (a != -1 && b != -1) {
        switch (func_L00_005E60A0(3)) {
        case 0:
            container_spawn_item(moby, *(s32 *)(pvars + 0x184));
            break;
        case 2:
            container_spawn_item(moby, *(s32 *)(pvars + 0x184));
        case 1:
            container_spawn_item(moby, *(s32 *)(pvars + 0x188));
            break;
        }
    } else if (a != -1 && a != b) {
        container_spawn_item(moby, a);
    } else if (b != -1) {
        container_spawn_item(moby, b);
    }
}
