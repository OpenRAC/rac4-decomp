#include "common.h"
#include "names/levels.h"
typedef unsigned int u128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32, s32);
/* Creates a class 0x326 object at arg0's position with parent as its parent and variant stored in its
   pvars; returns it, or 0 when the parent's state is negative or creation fails. */
u8 *repair_drone_spawn(u8 *parent, s32 variant) {
    u8 *drone;
    if (*(s8 *)(parent + 0x20) < 0) {
        return NULL;
    }
    drone = func_L00_005DD000(0x326, 0x60);
    if (drone != NULL) {
        *(u8 *)(drone + 0x30) = 0x40;
        *(u8 *)(drone + 0x20) = 0;
        *(u8 **)(drone + 0xB8) = parent;
        *(s8 *)(*(u8 **)(drone + 0xAC) + 0xD) = variant;
        *(u128 *)(drone + 0x10) = *(u128 *)(parent + 0x10);
        *(s32 *)(drone + 0x98) = 0;
        *(u16 *)(drone + 0x34) |= 0x41;
    }
    return drone;
}
