#include "common.h"
#include "names/game.h"

extern void hero_stop_sound(void *arg0, s32 arg1);

// Passes the caller's first argument and the constant 0x19 to `hero_stop_sound`.
void func_0051FCF8(void *arg0) {
    hero_stop_sound(arg0, 0x19);
}
