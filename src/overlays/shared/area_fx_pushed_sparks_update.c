/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    vu0_q pos;
    vu0_q velocity;
    f32 inner;
    f32 outer;
    f32 spin;
    f32 angle;
    s32 startAlpha;
    s32 alpha;
    s32 color;
    s32 life;
    s32 startLife;
    void *owner;
    s32 pad48[2];
} Spark;

typedef struct {
    u8 pad0[0xD0];
    vu0_q direction;
} Target;

typedef struct {
    s32 count;
    u8 pad4[0x14];
    Target *target;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Spark D_00399C90[];

extern f32 angle_add(f32, f32);
extern s32 timer_tick(s32 *);

/* Moves the object's sparks: they fade over their life, spin, and are pushed away from the target's
 * direction; a spark that has faded is freed. */
void area_fx_pushed_sparks_update(Moby *moby) {
    s32 i;
    vu0_q push;
    Vars *vars = moby->vars;
    Spark *sparks = D_00399C90;

    for (i = 0; i < 128; i++) {
        Spark *spark = &sparks[i];

        if (spark->owner == moby) {
            f32 left = (f32)spark->life / (f32)spark->startLife;

            spark->alpha = spark->startAlpha * left;
            spark->angle = angle_add(spark->angle, spark->spin);
            spark->pos = vu0_add_xyz(spark->pos, spark->velocity);
            push = vars->target->direction;
            vu0_normalize(&push);
            spark->velocity = vu0_add_xyz(spark->velocity, vu0_scale_xyz(push, vu0_lit_x(-0.0009f)));
            if (timer_tick(&spark->life)) {
                if (spark->alpha > 0) {
                    spark->alpha--;
                } else {
                    spark->owner = NULL;
                    vars->count--;
                }
            }
        }
    }
}
