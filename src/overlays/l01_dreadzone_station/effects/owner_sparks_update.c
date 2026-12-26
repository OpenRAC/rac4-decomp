/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Spark {
    vu0_q pos;
    vu0_q vel;
    u8 pad20[8];
    f32 step;
    f32 angle;
    s32 base_alpha;
    s32 alpha;
    s32 pad38;
    s32 life;
    s32 full_life;
    void *owner;
    u8 pad48[8];
} Spark;

extern Spark D_0022D510[];
extern f32 angle_add(f32, f32);
extern s32 timer_tick(s32 *);

/* Ages the sparks of one owner: fades each with its remaining life, spins and moves it, pushes it
   along a shrinking up vector, and frees it once it has faded out. */
void owner_sparks_update(void *owner) {
    vu0_q fall;
    Spark *spark;
    s32 i;
    register Spark *first __asm__("$3"); /* FAKEMATCH: a pinned stand-in for the address the loop makes itself; without it local-alloc serves the address before the halves of the constant and gives it $2. */

    fall = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
    first = D_0022D510;

    for (i = 0; i < 0x80; i++) {
        spark = &D_0022D510[i];
        if (spark->owner == owner) {
            {
                f32 ratio = (f32)spark->life / (f32)spark->full_life;
                spark->alpha = (s32)((f32)spark->base_alpha * ratio);
            }
            spark->angle = angle_add(spark->angle, spark->step);
            {
                vu0_q pos = vu0_add_xyz(spark->pos, spark->vel);
                fall = vu0_scale_lit(fall, -0.0009f);
                spark->pos = pos;
                spark->vel = vu0_add_xyz(spark->vel, fall);
            }
            if (timer_tick(&spark->life)) {
                if (spark->alpha > 0) {
                    spark->alpha--;
                } else {
                    spark->owner = 0;
                }
            }
        }
    }
}
