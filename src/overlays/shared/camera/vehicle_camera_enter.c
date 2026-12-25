#include "common.h"
#include "names/levels.h"
s32 func_L04_004DCF70();                        /* extern */

/* Sets up the vehicle camera and clears the halfword at +0x7E of the camera. */
void vehicle_camera_enter(void *camera) {
    func_L04_004DCF70();
    (*(s16 *)((u8 *)(camera) + 0x7E)) = 0;
}
