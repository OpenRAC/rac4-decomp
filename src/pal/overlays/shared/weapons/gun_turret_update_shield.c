#include "common.h"
#include "pal/l01_object_callback.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x26E];
    u8 countdown;
    u8 pad26F[0x282 - 0x26F];
    u8 timers[2];
} CallbackState;

extern s32 gun_turret_is_shielded(void *object);
extern void gun_turret_draw_shield(void *object);

/* While the turret is shielded and its shield is lit, counts down the shield timer and both hit
   timers and queues the shield drawing. */
void gun_turret_update_shield(void *object, CallbackState *state)
{
    u8 *timer;

    if (!gun_turret_is_shielded(object))
        return;

    if (state->countdown) {
        state->countdown--;
        timer = state->timers;
        do {
            if (*timer)
                (*timer)--;
            timer++;
        } while ((s32)timer < (s32)(state->timers + 2));
    }

    callback_list_append(&D_L01_00222B98, gun_turret_draw_shield, object);
}
