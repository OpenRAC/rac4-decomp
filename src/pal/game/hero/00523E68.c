#include "common.h"

// If both target objects are ready and func_00524010 returns data, apply it to each object.
extern void func_00474148(void *, s32, s32, f32);
extern s32 func_00524010(void *, s32, void *, void *);
/* Plays the animation pair chosen by func_00524010 on the two objects of weapon slot 3, when
   both exist and the first is in animation 1. */
void func_00523E68(void *hero) {
    void *first = *(void **)((u8 *)hero + 0x23E0);
    void *second = *(void **)((u8 *)hero + 0x23E4);
    s32 first_anim;
    s32 second_anim;
    if (first != 0 && second != 0 && *((u8 *)first + 0x54) == 1 &&
        func_00524010(hero, 0, &first_anim, &second_anim) != 0) {
        func_00474148(first, first_anim, 6, 0.0f);
        func_00474148(second, second_anim, 6, 0.0f);
    }
}
