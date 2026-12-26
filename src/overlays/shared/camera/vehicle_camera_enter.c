#include "common.h"
#include "names/levels.h"
s32 vehicle_camera_init();                        /* extern */

/* Sets up the vehicle camera and clears the halfword at +0x7E of the camera. */
void vehicle_camera_enter(void *camera) {
    vehicle_camera_init();
    (*(s16 *)((u8 *)(camera) + 0x7E)) = 0;
}
