#include "common.h"
#include "names/levels.h"

void camera_swing_place();                              /* extern */
void camera_swing_aim(s32);                           /* extern */

/* Updates the swing camera: places it, then aims it. */
void camera_swing_place_and_aim(s32 camera) {
    camera_swing_place();
    camera_swing_aim(camera);
}
