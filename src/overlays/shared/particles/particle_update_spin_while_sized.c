#include "common.h"
#include "names/game.h"
#include "names/levels.h"
s32 particle_free();                            /* extern */

/* Adds the spin step to the particle's angle and frees it once its size is 0 or less. */
void particle_update_spin_while_sized(void *particle) {
    (*(u8 *)((u8 *)(particle) + 8)) = (u8) ((*(u8 *)((u8 *)(particle) + 8)) + (*(u8 *)((u8 *)(particle) + 0x38)));
    if ((*(f32 *)((u8 *)(particle) + 0xC)) <= 0.0f) {
        (*(f32 *)((u8 *)(particle) + 0xC)) = 0.0f;
        particle_free();
    }
}
