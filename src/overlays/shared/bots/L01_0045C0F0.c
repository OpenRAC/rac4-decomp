#include "common.h"
void func_L01_0045A838(void);
void func_L01_0045A690(void);
/* Action handler: on event 2 lobs a projectile when a record is linked at pvars +0x410,
   otherwise calls func_L01_0045A690. Always returns 1. */
s32 func_L01_0045C0F0(u8 *moby, s32 event) {
    u8 *pvars = *(u8 **)(moby + 0xAC);
    if (event == 2) {
        if (*(s32 *)(pvars + 0x410) != 0) func_L01_0045A838();
        else func_L01_0045A690();
    }
    return 1;
}
