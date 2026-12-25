/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0xBC];
    s16 fBC;
} Held;

typedef struct {
    u8 pad0[0x250];
    vu0_q f250;
    u8 pad260[0x50];
    Held *f2B0;
} Body;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2E40];
    void *f2EF0;
    Body *f2EF4;
} Player;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0xD4];
    u8 *fD4;
} TextureTable;

extern Player *D_00362DB8[];
extern s32 D_002227D0[2];
extern TextureTable D_00295718;

extern s32 func_0046CE70(void *, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q func_004784B8(f32);

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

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

/* A size times a factor. */
static __inline__ f32 times(f32 a, f32 b) {
    return a * b;
}

/* Resizes *v to length, but at most to limit. Every caller here passes a length of 0.3 below the limit of 1.0, so
 * the test itself folds away and only the load of the limit is left. */
static __inline__ vu0_q resize_limited(const vu0_q *v, f32 length, f32 limit) {
    if (length > limit) {
        length = limit;
    }
    return vu0_resize_at(v, length);
}

/* The texture of a spark. */
static __inline__ u8 texture(s32 index) {
    return D_00295718.fD4[index];
}

/* Throws sparks over the first of ten players that is near an object: on the collision shapes of
 * what the player's body holds and then on those of the player. Returns whether one was near. */
s32 func_L13_004E1DB0(Moby *moby) {
    f32 range = 4.5f;
    s32 i;
    Player *player;

    for (i = 0, player = D_00362DB8[0]; i < 10; player = D_00362DB8[++i]) {
        if (player != 0) {
            if (player->f2EF4 != 0 && player->f2EF4->f2B0 != 0 && player->f2EF4->f2B0->fBC == 0x20AE) {
                range = 6.0f;
            }
            if (within(player->position, moby->position, range)) {
                s32 step;
                s32 pass;
                Held *held;
                vu0_q capsule_start;
                vu0_q capsule_end;
                s32 count;
                s32 n;
                u8 *spark;

                if (player->f2EF4 != 0) {
                    held = player->f2EF4->f2B0;

                    for (step = 0; step < 8; step++) {
                        count = func_0046CE70(held, 0);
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
                                    func_00473078(&offset, 0.0f, radius);
                                    pos = vu0_add_xyz(pos, offset);
                                    n = func_00472F10(2.0f, 5.0f);
                                    size = func_00472EB8(0.8f, 1.3f) * radius;
                                    drift = player->f2EF4->f250;
                                    drift = resize_limited(&drift, 0.3f, 1.0f);
                                    func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x7F, 0x7F,
                                                      size * 210000.0f, 0.02f * 210000.0f, -0.0012f, 1);
                                    n *= -2;
                                    spark = func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x30, 0x30,
                                                                 size * 6.0f * 210000.0f, 0.04f * 210000.0f, -0.0012f, 0);
                                    if (spark != 0) {
                                        spark[2] = texture(0);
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
                                    t = func_00472EB8(0.0f, 1.0f);

                                    pos = vu0_lerp_xyz(capsule_start, capsule_end, vu0_float_x(t));
                                    jitter = func_004784B8(radius * 0.4f);
                                    pos = vu0_add_xyz(pos, jitter);
                                    n = func_00472F10(2.0f, 5.0f);
                                    size = func_00472EB8(0.8f, 1.3f) * radius;
                                    func_00473078(&offset, 0.0f, radius * 0.4f);
                                    drift = player->f2EF4->f250;
                                    drift = resize_limited(&drift, 0.3f, 1.0f);
                                    func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x7F, 0x7F,
                                                      size * 210000.0f, 0.02f * 210000.0f, -0.0012f, 1);
                                    n *= -2;
                                    spark = func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x30, 0x30,
                                                                 size * 6.0f * 210000.0f, 0.04f * 210000.0f, -0.0012f, 0);
                                    if (spark != 0) {
                                        spark[2] = texture(0);
                                    }
                                }
                            }
                        }
                    }
                }
                for (pass = 0; pass < 8; pass++) {
                    count = func_0046CE70(player->f2EF0, 0);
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
                                func_00473078(&offset, 0.0f, radius);
                                pos = vu0_add_xyz(pos, offset);
                                n = func_00472F10(2.0f, 5.0f);
                                size = func_00472EB8(0.8f, 1.3f) * radius;
                                func_00473078(&offset, 0.0f, radius * 0.4f);
                                way = (vu0_q *)D_002227D0;
                                if (player->f2EF4 != 0) {
                                    way = &player->f2EF4->f250;
                                }
                                drift = *way;
                                drift = resize_limited(&drift, 0.3f, 1.0f);
                                func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x7F, 0x7F,
                                                  size * 210000.0f, 0.02f * 210000.0f, -0.0012f, 1);
                                n *= -2;
                                spark = func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x30, 0x30,
                                                             times(size, 6.0f) * 210000.0f, 0.04f * 210000.0f, -0.0012f, 0);
                                if (spark != 0) {
                                    spark[2] = texture(0);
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
                                t = func_00472EB8(0.0f, 1.0f);

                                pos = vu0_lerp_xyz(capsule_start, capsule_end, vu0_float_x(t));
                                jitter = func_004784B8(radius * 0.4f);
                                pos = vu0_add_xyz(pos, jitter);
                                n = func_00472F10(2.0f, 5.0f);
                                size = func_00472EB8(0.8f, 1.3f) * radius;
                                func_00473078(&offset, 0.0f, radius * 0.4f);
                                way = (vu0_q *)D_002227D0;
                                if (player->f2EF4 != 0) {
                                    way = &player->f2EF4->f250;
                                }
                                drift = *way;
                                drift = resize_limited(&drift, 0.3f, 1.0f);
                                func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x7F, 0x7F,
                                                  size * 210000.0f, 0.02f * 210000.0f, -0.0012f, 1);
                                n *= -2;
                                spark = func_L00_0061AB40(&pos, &drift, (func_00472E70(20, 30) * 5 + 2) / 6, 0x102080, n, 0x30, 0x30,
                                                             times(size, 6.0f) * 210000.0f, 0.04f * 210000.0f, -0.0012f, 0);
                                if (spark != 0) {
                                    spark[2] = texture(0);
                                }
                            }
                        }
                    }
                }
                return 1;
            }
        }
    }
    return 0;
}
