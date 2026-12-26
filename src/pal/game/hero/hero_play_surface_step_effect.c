#include "common.h"
#include "names/pal/game.h"

extern void hero_play_footstep_sound(void *, unsigned char, int, int, int);
extern void func_00520F30(void *, int, int, int);

// PAL version of func_00512D08 (6 instead of 7 in the second call): sets a status flag byte on the object and applies a status effect to it.
void hero_play_surface_step_effect(void *arg0) {
    void *obj = arg0;
    hero_play_footstep_sound(obj, ((unsigned char *)obj)[0x43B], 0, 1, 0x32);
    func_00520F30(obj, 0x1C, 6, 0);
}
