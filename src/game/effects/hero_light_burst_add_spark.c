/* Adapted from OpenRAC's matched PAL func_004290A0, integrated in #277. */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    vu0_q velocity, acceleration, origin, position, direction;
    f32 angle[3], step[3], scale[3];
    f32 angle2[3], step2[3], scale2[3];
    s32 lifetime;
    u8 *owner;
    s32 remaining, duration, elapsed;
} Spark;

extern Spark hero_light_burst_arcs[12];
extern f32 rand_range(f32 low, f32 high);

/* Reserve a spark and seed the angles and scales of both parts. */
void hero_light_burst_add_spark(u8 *owner, const vu0_q *direction, s32 duration)
{
    u8 *info = *(u8 **)(owner + 0xAC);
    Spark *spark = hero_light_burst_arcs;

    do {
        if (!spark->owner) {
            spark->owner = owner;
            spark->origin = *(vu0_q *)(*(u8 **)(info + 0x1C) + 0xF0);
            spark->direction = *direction;
            spark->angle[0] = rand_range(-3.1415927f, 3.1415927f);
            spark->angle[1] = rand_range(-3.1415927f, 3.1415927f);
            spark->angle[2] = rand_range(-3.1415927f, 3.1415927f);
            spark->angle2[0] = rand_range(-3.1415927f, 3.1415927f);
            spark->angle2[1] = rand_range(-3.1415927f, 3.1415927f);
            spark->angle2[2] = rand_range(-3.1415927f, 3.1415927f);
            spark->duration = duration;
            spark->elapsed = 0;
            spark->step[2] = spark->step[1] = spark->step[0] = 0.0001f;
            spark->step2[2] = spark->step2[1] = spark->step2[0] = 0.0001f;
            spark->scale[2] = spark->scale[1] = spark->scale[0] = 0.25f;
            spark->scale2[2] = spark->scale2[1] = spark->scale2[0] = 0.25f;
            spark->lifetime = 20;
            qzero_f4(&spark->velocity);
            qzero_f4(&spark->acceleration);
            spark->remaining = duration;
            break;
        }
        ++spark;
    } while ((s32)spark < (s32)(hero_light_burst_arcs + 12));
}

