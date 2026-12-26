/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern void platform_carry_point(void *, void *, s32);
extern void particle_free(void *);

// Adds the vector at +0x30 to the vectors at +0x10 and +0x20 (xyz lanes), runs `platform_carry_point` on
// both, subtracts the float at +0x3C (as an integer, shifted into the top byte) from the word at +0x4,
// copies the result to +0xC and calls `particle_free` when it goes negative.
void particle_update_streak_carried(u8 *arg0) {
    vu0_q step = *(vu0_q *)(arg0 + 0x30);
    vu0_q first;
    vu0_q second;
    s32 color;

    __asm__("vadd.xyz %0, %1, %2" : "=j"(first) : "0"(*(vu0_q *)(arg0 + 0x10)), "j"(step));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(second) : "0"(*(vu0_q *)(arg0 + 0x20)), "j"(step));
    *(vu0_q *)(arg0 + 0x10) = first;
    *(vu0_q *)(arg0 + 0x20) = second;
    platform_carry_point(arg0 + 0x10, arg0 + 0x10, 0);
    platform_carry_point(arg0 + 0x20, arg0 + 0x20, 0);
    color = *(s32 *)(arg0 + 4) - ((s32)*(f32 *)(arg0 + 0x3C) << 24);
    *(s32 *)(arg0 + 4) = color;
    *(s32 *)(arg0 + 0xC) = color;
    if (color < 0) {
        particle_free(arg0);
    }
}
