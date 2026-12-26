#include "common.h"
#include "names/game.h"

extern void hero_play_footstep_sound(void *, unsigned char, int, int, int);
extern void func_0051FD70(void *, int, int, int);

// Sets a status flag byte on the object and applies a status effect to it.
void hero_play_surface_step_effect(void *arg0) {
    void *obj = arg0;
    hero_play_footstep_sound(obj, ((unsigned char *)obj)[0x43B], 0, 1, 0x32);
    func_0051FD70(obj, 0x1C, 7, 0);
}
