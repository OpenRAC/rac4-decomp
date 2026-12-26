/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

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
    u8 pad0[0x2EF0];
    u8 *body;
} Target;

typedef struct {
    s32 count;
    u8 pad4[0x18];
    Target *target;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

extern Spark hero_light_burst_motes[];

extern f32 angle_add(f32, f32);
extern void up_vector_at(vu0_q *, vu0_q *, s32);
extern s32 timer_tick(s32 *);

/* 1 when a spark belongs to an object. */
static __inline__ s32 is_owned(Spark *s, Moby *m) {
    return s->owner == m;
}

/* Turns an angle by a step. */
static __inline__ void turn_by(f32 *a, f32 b) {
    *a = angle_add(*a, b);
}

/* Counts the life of a spark down; 1 when it is over. */
static __inline__ u8 is_over(Spark *s) {
    return timer_tick(&s->life) != 0;
}

/* 1 while a spark still has some opacity. */
static __inline__ s32 is_visible(Spark *s) {
    return s->alpha > 0;
}

/* Moves the object's sparks: they fade over their life, spin, and are pushed away from the target's
 * direction; a spark that has faded is freed. */
void hero_light_burst_update_sparks(Moby *moby) {
    s32 i;
    vu0_q push;
    Vars *vars = moby->vars;
    Spark *sparks = hero_light_burst_motes;

    for (i = 0; i < 64; i++) {
        Spark *spark = &sparks[i];

        if (is_owned(spark, moby)) {
            f32 left = (f32)spark->life / (f32)spark->startLife;

            spark->alpha = spark->startAlpha * left;
            turn_by(&spark->angle, spark->spin);
            spark->pos = vu0_add_xyz(spark->pos, spark->velocity);
            up_vector_at((vu0_q *)(vars->target->body + 0x10), &push, 0);
            push = vu0_scale_xyz(push, vu0_lit_x(-0.0009f));
            spark->velocity = vu0_add_xyz(spark->velocity, push);
            if (is_over(spark)) {
                if (is_visible(spark)) {
                    spark->alpha--;
                } else {
                    spark->owner = NULL;
                    vars->count--;
                }
            }
        }
    }
}
