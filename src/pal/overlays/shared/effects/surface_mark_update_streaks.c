/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x70];
    u8 active;
    u8 pad01[7];
    f32 distance;
    f32 speed;
    vu0_q position;
    vu0_q velocity;
} Streak;

typedef struct {
    vu0_q down;
    s16 lowLife;
    s16 highLife;
    f32 gravity;
    u8 count;
    u8 active;
    u16 made;
    u32 color;
    f32 size;
    u8 pad24[2];
    s16 chance;
    f32 range;
    f32 rest;
    f32 rate;
    u8 pad34[0x3C];
    Streak streaks[1];
} Burst;

typedef struct {
    u8 pad00[2];
    u8 texture;
    u8 blend_mode;
    u8 pad04[5];
    u8 f9;
} Particle;

#define STREAK ((Streak *)(i * 48 + (u32)burst))

extern u8 *particle_texture_table[];

extern s32 rand_below_pal(s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern vu0_q vector_random_in_box(f32);
extern Particle *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* The length of a vector's first three lanes. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    saved[1] = vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved);
    return vu0_read_x(saved[1]);
}

/* Clears a vector. */
static __inline__ void clear(vu0_q *v) {
    *v = 0;
}

/* The part of the full size that is left: from the whole down to a fifth. */
static __inline__ f32 most_of(f32 left, f32 range) {
    return left / range * 0.8f + (1.0f - 0.8f);
}

/* Moves the streaks of a burst and leaves a trail of particles behind each: the particles shrink with the distance that
   the streak has flown, and a streak ends when it has flown the whole range.
   The count in last[0] and the empty loop over it are on the disc: they are what is left of a constructor for old[]. */
void surface_mark_update_streaks(void *moby, Burst *burst, u32 color, s32 last_ones) {
    s32 last[4];
    vu0_q old[burst->count];
    vu0_q fall;
    vu0_q step;
    s32 i;
    s32 n;

    last[0] = burst->count - 1;
    for (n = last[0]; n != -1; n--) {
    }
    fall = burst->down;
    fall = vu0_scale_xyz(fall, vu0_float_x(-(burst->gravity * 0.020000001f)));
    for (i = 0; i < burst->count; i++) {
        if (STREAK->active) {
            f32 amount;
            s32 count;

            if (i >= burst->count - 2) {
                last_ones = 1;
                color = 0x7F0D5874;
            }
            *(i + old) = STREAK->position;
            STREAK->position = vu0_add_xyz(STREAK->position, STREAK->velocity);
            if (burst->gravity > 0.0f) {
                STREAK->velocity = vu0_add_xyz(STREAK->velocity, fall);
            }
            amount = burst->rate * (1.5f / STREAK->speed);
            count = amount;
            burst->rest += amount - count;
            if (burst->rest >= 1.0f) {
                burst->rest -= 1.0f;
                count++;
            }
            if (count > 0) {
                vu0_q way;
                f32 length;
                f32 distance;
                s32 k;

                {
                    f32 speed = STREAK->speed / count;
                    vu0_q flight = STREAK->velocity;
                    vu0_q weight = vu0_ones();
                    vu0_q saved[2];
                    vu0_q sum;
                    s32 state;

                    vu0_resize_start(flight, speed, weight, way, sum, state);
                    saved[0] = sum;
                    if (vu0_low_word(sum)) {
                        way = vu0_times_q(flight, state);
                    } else {
                        way = vu0_clear_xyz(way);
                    }
                }
                step = way;
                distance = STREAK->distance;
                length = length_of(way);
                for (k = 0; k < count; k++) {
                    vu0_q at;
                    vu0_q none;
                    s32 life;
                    f32 part;
                    f32 scale = 210000.0f;
                    f32 big;
                    f32 small;
                    Particle *particle;

                    distance += length;
                    *(i + old) = vu0_add_xyz(*(i + old), step);
                    life = (rand_int_pal(burst->lowLife, burst->highLife) * 5 + 2) / 6;
                    small = burst->size * rand_range_pal(1.5f, 2.0f);
                    part = most_of(burst->range - distance, burst->range);
                    at = *(i + old);
                    big = small + small;
                    small *= part;
                    big *= part;
                    way = vector_random_in_box(burst->size * 0.15f);
                    *(i + old) = vu0_add_xyz(*(i + old), way);
                    clear(&none);
                    particle = particle_spawn_size_color_blend(&at, &none, life, rand_int_pal(-1, 1), color, 0, small * scale,
                                             big * scale, 0.0f, 0);
                    if (particle != 0) {
                        particle->f9 = 0xF2;
                        particle->texture = particle_texture_table[102][rand_int_pal(1, 3)];
                        if (last_ones || (burst->chance > 0 && rand_below_pal(burst->chance) == 0)) {
                            particle->blend_mode = 0x44;
                        }
                        burst->made++;
                    }
                }
            }
            STREAK->distance += STREAK->speed;
            if (STREAK->distance >= burst->range) {
                STREAK->active = 0;
                burst->active--;
            }
        }
    }
}
