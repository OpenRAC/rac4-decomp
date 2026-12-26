#include "common.h"
#include "names/levels.h"

extern s32 pickup_is_health(void *);
extern s32 pickup_is_enabled(void *);
extern void pickup_reset(void *, s32, s32);
extern void pickup_spawn_display_model(void *);

/* If the pickup is enabled, resets it when its state is not 0 and sets the pvar timer at +0xE0
   to 30000; when the state is 0 it sets the timer to 30. */
void pickup_try_respawn(void *pickup, s32 reset_arg1, s32 reset_arg2) {
    char *pvars;

    if (pickup == 0) {
        return;
    }
    if (*(u8 *)((char *)pickup + 0x20) == 0xFE) {
        return;
    }
    if (*(u8 *)((char *)pickup + 0x20) == 0xFD) {
        return;
    }
    pvars = *(char **)((char *)pickup + 0xAC);
    if (*(u8 *)((char *)pickup + 0x20) == 0xFE) {
        return;
    }
    if (*(u8 *)((char *)pickup + 0x20) == 0xFD) {
        return;
    }
    if (pickup_is_enabled(pickup) == 0) {
        return;
    }
    *(s32 *)(pvars + 0xF4) = 1;
    if (pickup_is_health(pickup) != 0) {
        pickup_spawn_display_model(pickup);
    }
    if (*(u8 *)((char *)pickup + 0x20) != 0) {
        *(s32 *)(pvars + 0xE0) = 0x7530;
        pickup_reset(pickup, reset_arg1, reset_arg2);
    } else {
        *(s32 *)(pvars + 0xE0) = 0x1E;
    }
}
