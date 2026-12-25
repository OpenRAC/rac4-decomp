#include "common.h"
#include "names/game.h"

/* Passes the float at 0x1784 and the float at 0x1780 to `math_approach`, with the first float parameter as a third argument when the first float is below the second, else the second float parameter. */
extern void math_approach(void *, f32, f32);

/* Moves the hero's speed toward the target speed, by at most accel while below it and decel
   otherwise. */
void hero_approach_speed(void *hero, f32 accel, f32 decel) {
    f32 target;

    target = *(f32 *)((u8 *)hero + 0x1780);
    if (*(f32 *)((u8 *)hero + 0x1784) < target) {
        math_approach((u8 *)hero + 0x1784, target, accel);
        return;
    }
    math_approach((u8 *)hero + 0x1784, target, decel);
}
