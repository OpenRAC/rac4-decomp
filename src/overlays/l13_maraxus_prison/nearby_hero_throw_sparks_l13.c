/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_13.h"
#include "names/levels.h"

typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0xBC];
    s16 class_id;
} HeldMoby;

typedef struct {
    u8 pad0[0x250];
    vu0_q f250;
    u8 pad260[0x50];
    HeldMoby *held_moby;
} VehicleBody;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E40];
    void *moby;
    VehicleBody *vehicle;
} Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0xD4];
    u8 *spark_textures;
} SparkTextureTable;

extern Player *hero_list[];
extern s32 hero_spark_default_drift[2];
extern SparkTextureTable D_00295698;

extern s32 moby_collect_volumes(void *, s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern u8 *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q vector_random_in_box(f32);

/* Returns v with its w lane set to 1. */
static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Copies a vector. */
static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Whether two points are closer than range. */
static __inline__ s32 within(vu0_q a, vu0_q b, f32 range) {
    vu0_q saved[1];
    s32 near;
    s32 acc;
    vu0_q delta = vu0_sub_xyz(a, b);
    vu0_q sum = vu0_sum_acc(vu0_square(delta), vu0_ones(), acc);

    saved[0] = sum;
    near = vu0_read_x(sum) < range * range;
    return (u8)near;
}

/* Resizes *v to length, but at most to limit. Every caller here passes a length of 0.3 below the limit of 1.0, so
 * the test itself folds away and only the load of the limit is left. */
static __inline__ vu0_q resize_limited(const vu0_q *v, f32 length, f32 limit) {
    if (length > limit) {
        length = limit;
    }
    return vu0_resize_at(v, length);
}

/* Throws sparks over the first of ten players that is near an object: on the collision shapes of
 * what the player's body holds and then on those of the player. Returns whether one was near. */
s32 nearby_hero_throw_sparks_l13(Moby *moby) {
    f32 range = 4.5f;
    s32 i;
    Player *player;

    for (i = 0, player = hero_list[0]; i < 10; player = hero_list[++i]) {
        if (player != 0) {
            if (player->vehicle != 0 && player->vehicle->held_moby != 0 && player->vehicle->held_moby->class_id == 0x20AE) {
                range = 6.0f;
            }
            if (within(player->position, moby->position, range)) {
                s32 pass;
                HeldMoby *held;
                s32 later;
                vu0_q capsule_start;
                vu0_q capsule_end;
                s32 count;
                s32 n;
                u8 *spark;

                if (player->vehicle != 0) {
                    held = player->vehicle->held_moby;

                    for (pass = 0; pass < 8;) {
                        s32 next;

                        count = moby_collect_volumes(held, 0);
                        next = pass + 1;
                        if (count != 0) {
                            Shape *shape = (Shape *)0x70000000;
                            s32 k;

                            for (k = 0; k < count; k++, shape++) {
                                vu0_q start = shape->start;
                                vu0_q raw = shape->end;
                                vu0_q end = raw;
                                f32 radius = vec_w(start);

                                if (vec_w(raw) == 0.0f) {
                                    vu0_q offset;
                                    vu0_q pos;
                                    vu0_q drift;
                                    f32 size;

                                    copy(&pos, start);
                                    pos = with_w_one(pos);
                                    vector_random_speed(&offset, 0.0f, radius);
                                    pos = vu0_add_xyz(pos, offset);
                                    n = rand_range_signed(2.0f, 5.0f);
                                    size = rand_range(0.8f, 1.3f) * radius;
                                    drift = player->vehicle->f250;
                                    drift = resize_limited(&drift, 0.3f, 1.0f);
                                    particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x7F, 0x7F,
                                                      size * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 1);
                                    n *= -2;
                                    spark = particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x30, 0x30,
                                                                 size * 6.0f * 210000.0f, 0.04f * 210000.0f, -0.00083333335f, 0);
                                    if (spark != 0) {
                                        spark[2] = D_00295698.spark_textures[0];
                                    }
                                } else {
                                    vu0_q offset;
                                    vu0_q pos;
                                    vu0_q drift;
                                    vu0_q jitter;
                                    f32 size;
                                    f32 t;

                                    capsule_start = with_w_one(start);
                                    capsule_end = with_w_one(end);
                                    t = rand_range(0.0f, 1.0f);

                                    pos = vu0_lerp_xyz(capsule_start, capsule_end, vu0_float_x(t));
                                    jitter = vector_random_in_box(radius * 0.4f);
                                    pos = vu0_add_xyz(pos, jitter);
                                    n = rand_range_signed(2.0f, 5.0f);
                                    size = rand_range(0.8f, 1.3f) * radius;
                                    vector_random_speed(&offset, 0.0f, radius * 0.4f);
                                    drift = player->vehicle->f250;
                                    drift = resize_limited(&drift, 0.3f, 1.0f);
                                    particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x7F, 0x7F,
                                                      size * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 1);
                                    n *= -2;
                                    spark = particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x30, 0x30,
                                                                 size * 6.0f * 210000.0f, 0.04f * 210000.0f, -0.00083333335f, 0);
                                    if (spark != 0) {
                                        spark[2] = D_00295698.spark_textures[0];
                                    }
                                }
                            }
                        }
                        pass = next;
                    }
                }
                for (pass = 0; pass < 8;) {
                    count = moby_collect_volumes(player->moby, 0);
                    later = pass + 1;
                    if (count != 0) {
                        Shape *shape = (Shape *)0x70000000;
                        s32 k;

                        for (k = 0; k < count; k++, shape++) {
                            vu0_q start = shape->start;
                            vu0_q raw = shape->end;
                            vu0_q end = raw;
                            f32 radius = vec_w(start);

                            if (vec_w(raw) == 0.0f) {
                                vu0_q offset;
                                vu0_q pos;
                                vu0_q drift;
                                vu0_q *way;
                                f32 size;

                                copy(&pos, start);
                                pos = with_w_one(pos);
                                vector_random_speed(&offset, 0.0f, radius);
                                pos = vu0_add_xyz(pos, offset);
                                n = rand_range_signed(2.0f, 5.0f);
                                size = rand_range(0.8f, 1.3f) * radius;
                                vector_random_speed(&offset, 0.0f, radius * 0.4f);
                                way = (vu0_q *)hero_spark_default_drift;
                                if (player->vehicle != 0) {
                                    way = &player->vehicle->f250;
                                }
                                drift = *way;
                                drift = resize_limited(&drift, 0.3f, 1.0f);
                                particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x7F, 0x7F,
                                                  size * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 1);
                                n *= -2;
                                spark = particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x30, 0x30,
                                                             size * 6.0f * 210000.0f, 0.04f * 210000.0f, -0.00083333335f, 0);
                                if (spark != 0) {
                                    spark[2] = D_00295698.spark_textures[0];
                                }
                            } else {
                                vu0_q offset;
                                vu0_q pos;
                                vu0_q drift;
                                vu0_q *way;
                                vu0_q jitter;
                                f32 size;
                                f32 t;

                                capsule_start = with_w_one(start);
                                capsule_end = with_w_one(end);
                                t = rand_range(0.0f, 1.0f);

                                pos = vu0_lerp_xyz(capsule_start, capsule_end, vu0_float_x(t));
                                jitter = vector_random_in_box(radius * 0.4f);
                                pos = vu0_add_xyz(pos, jitter);
                                n = rand_range_signed(2.0f, 5.0f);
                                size = rand_range(0.8f, 1.3f) * radius;
                                vector_random_speed(&offset, 0.0f, radius * 0.4f);
                                way = (vu0_q *)hero_spark_default_drift;
                                if (player->vehicle != 0) {
                                    way = &player->vehicle->f250;
                                }
                                drift = *way;
                                drift = resize_limited(&drift, 0.3f, 1.0f);
                                particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x7F, 0x7F,
                                                  size * 210000.0f, 0.02f * 210000.0f, -0.00083333335f, 1);
                                n *= -2;
                                spark = particle_type_61_spawn(&pos, &drift, rand_int(20, 30), 0x102080, n, 0x30, 0x30,
                                                             size * 6.0f * 210000.0f, 0.04f * 210000.0f, -0.00083333335f, 0);
                                if (spark != 0) {
                                    spark[2] = D_00295698.spark_textures[0];
                                }
                            }
                        }
                    }
                    pass = later;
                }
                return 1;
            }
        }
    }
    return 0;
}
