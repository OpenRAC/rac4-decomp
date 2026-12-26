#include "common.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

extern void flying_rider_reset_if_destroyed(void *);
extern s32 flying_rider_is_destroyed(void *);
extern void moby_motion_update(void *);
extern void gun_draw_muzzle_pulses(void *);
extern PalObjectCallbackNode *draw_callbacks_short;

/* Updates the object, then marks its state and queues its callback when it is not complete. */
void flying_rider_update_gun(void *arg0) {
    u8 *state = *(u8 **)((u8 *)arg0 + 0xAC);
    PalObjectCallback cb;
    flying_rider_reset_if_destroyed(arg0);
    if (flying_rider_is_destroyed(arg0) == 0) {
        *(state + 0x85) = 2;
        moby_motion_update(arg0);
        cb = gun_draw_muzzle_pulses;
        callback_list_append_pal(&draw_callbacks_short, cb, arg0);
    }
}
