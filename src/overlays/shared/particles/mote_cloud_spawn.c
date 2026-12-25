#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));
extern u8 *func_L00_005DD000(s32, s32);
extern void mote_cloud_init_motes(void *);

/* Creates a class 0x26A9 object at the source's position, records the source and two values in
   its pvars (the second becomes -1 above 0xFE) and sets up its motes. Returns it, or 0. */
void *mote_cloud_spawn(u8 *source, s32 arg1, s32 arg2) {
    u8 *cloud;
    u8 *vars;
    u128 position;

    cloud = func_L00_005DD000(0x26A9, 0x310);
    if (cloud != 0) {
        vars = *(u8 **)(cloud + 0xAC);
        *(s32 *)(vars + 0x00) = arg1;
        *(s32 *)(vars + 0x08) = (arg2 <= 0xFE) ? arg2 : -1;
        *(s32 *)(vars + 0x04) = (s32)source;
        position = *(u128 *)(source + 0x10);
        *(u8 *)(cloud + 0x30) = 0xFF;
        *(u128 *)(cloud + 0x10) = position;
        *(u16 *)(cloud + 0x32) = *(u16 *)(source + 0x32);
        mote_cloud_init_motes(cloud);
    }
    return cloud;
}
