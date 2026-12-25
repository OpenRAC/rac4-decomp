/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"

/* Adds amount to the hero's health up to his maximum, starts a 360-frame timer and copies the
   value to the health display. */
void hero_heal(void *hero_ptr, f32 amount) {
    u8 *hero = hero_ptr;
    f32 a;
    f32 b;
    f32 health;
    void *obj;
    void *sub;

    if (hero[0x266D] == 0) {
        return;
    }
    if (amount <= 0.0f) {
        return;
    }
    a = *(f32 *)(hero + 0x2E20) + amount;
    b = *(f32 *)(hero + 0x2F24);
    *(s32 *)(hero + 0x2ED8) = 0x168;
    health = a > b ? b : a;
    *(f32 *)(hero + 0x2E20) = health;
    obj = *(void **)(hero + 0x2F28);
    if (obj != NULL) {
        sub = *(void **)((u8 *)obj + 4);
        if (sub != NULL) {
            *(f32 *)((u8 *)sub + 0x44) = health;
        }
    }
}
