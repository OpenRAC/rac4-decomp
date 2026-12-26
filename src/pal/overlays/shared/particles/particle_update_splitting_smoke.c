/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    f32 phase;
    s16 age;
    s16 settled;
    u8 flags;
    u8 scale;
    u8 pad1A[2];
    s32 owner;
} Smoke;

typedef struct {
    u8 type;
    u8 flags;
    u8 texture;
    u8 render;
    u32 color;
    u8 spin;
    u8 f9;
    s16 life;
    f32 size;
    vu0_q position;
    Smoke smoke;
} Particle;

typedef struct {
    vu0_q velocity;
    s32 owner;
    s32 mask;
    s32 f18;
    f32 f1C;
    s32 f20;
} Query;

extern u8 *particle_texture_tables_l00[];
extern vu0_q coll_hit_point[];
extern vu0_q coll_hit_normal[];
extern s32 timer_tick_short(s16 *);
extern f32 rand_range_pal(f32, f32);
extern u8 *particle_spawn_scaled_smoke(vu0_q *, vu0_q *, u8, s32, u8, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, Query *);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern void particle_free(Particle *);

/* The size a puff of this scale has at a base size. */
static __inline__ f32 size_of(Smoke *d, f32 base) {
    return (f32)d->scale * 0.03125f * base;
}

/* The vector (x, y, z, 0). */
static __inline__ vu0_q vector_of(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* A random vector inside a cube of half size spread. */
static __inline__ vu0_q random_offset(f32 spread) {
    f32 x = rand_range_pal(-spread, spread);
    f32 y = rand_range_pal(-spread, spread);
    f32 z = rand_range_pal(-spread, spread);
    return vector_of(x, y, z);
}

/* The velocity scaled by a random factor. */
static __inline__ vu0_q slowed(const vu0_q *velocity, f32 low, f32 high) {
    f32 rate = rand_range_pal(low, high);
    return vu0_scale_xyz(*velocity, vu0_float_x(rate));
}

/* A random change of up to a fifth of the velocity; it never points up. */
static __inline__ vu0_q random_push(vu0_q velocity) {
    vu0_q part = vu0_scale_xyz(velocity, vu0_lit_x(0.2f));
    f32 highest = 0.0f;
    f32 rx = vec_x(part);
    f32 ry = vec_y(part);
    f32 rz = vec_z(part);
    f32 x = rand_range_pal(-rx, rx);
    f32 y = rand_range_pal(-ry, ry);
    f32 z = rand_range_pal(-rz, highest);
    return vector_of(x, y, z);
}

/* The sum of *a and b. */
static __inline__ vu0_q moved(vu0_q b, const vu0_q *a) {
    return vu0_add_xyz(*a, b);
}

/* v with its x scaled by k. */
static __inline__ vu0_q scale_x(vu0_q v, vu0_q k) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* v with its y scaled by k. */
static __inline__ vu0_q scale_y(vu0_q v, vu0_q k) {
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(k));
    return v;
}

/* v rising a little. */
static __inline__ vu0_q rise(vu0_q v) {
    return vu0_add_z(v, vu0_lit_x(0.011520001f));
}

/* Updates a smoke puff: when its timer ends it breaks into two, and where it hits the world it settles on the surface. A
 * settled puff shrinks until it is freed; until then it grows. query.velocity is read before it is set, as on the disc: it is
 * only scaled there, and every query that is used sets it afterwards. */
void particle_update_splitting_smoke(Particle *p) {
    Smoke *d = &p->smoke;
    Query query;
    vu0_q speed, start;
    vu0_q from, to;
    vu0_q normal;
    Particle *child;
    f32 spread, alpha, direction;
    s32 hit;
    u8 flags;
    u8 *textures;

    if (p->life != 0 && timer_tick_short(&p->life)) {
        f32 low = 0.5f;
        f32 high = 0.7f;

        d->flags |= 0x88;
        spread = p->size / size_of(d, 900000.0f);
        p->size *= 0.8f;
        speed = slowed(&d->velocity, low, high);
        start = moved(random_offset(spread), &p->position);
        speed = moved(random_push(d->velocity), &speed);
        child = (Particle *)particle_spawn_scaled_smoke(&start, &speed, (d->flags & 0x10) | 0x88, d->owner, d->scale, 0x80);
        if (child != 0) {
            child->life = 2;
            child->size = p->size;
        }
        d->velocity = slowed(&d->velocity, low, high);
        d->velocity = moved(random_push(d->velocity), &d->velocity);
        child->position = moved(random_offset(spread), &child->position);
    }
    hit = 0;
    textures = particle_texture_tables_l00[0];
    {
        s32 frame = p->texture - textures[0];
        p->texture = textures[(p->life + d->settled + frame) & 7];
    }
    to = vu0_add_xyz(p->position, d->velocity);
    if (d->age > 2) {
        from = vu0_sub_xyz(p->position, d->velocity);
    } else {
        from = p->position;
    }
    query.velocity = vu0_scale_xyz(query.velocity, vu0_lit_x(0.01f));
    flags = d->flags;
    if (flags & 8) {
        if (!(p->color & 0xFF000000)) {
            goto kill;
        }
        d->flags = flags | 8;
        if (!(d->flags & 0x10)) {
            hit = coll_test_line(&from, &to, 4, d->owner, 0) != 0;
        }
    } else {
        query.owner = d->owner;
        query.mask = 0x801;
        query.f1C = 1.0f;
        query.velocity = d->velocity;
        if (flags & 0x40) {
            qzero_f4(&query.velocity);
        }
        query.f20 = 1;
        if (!(d->flags & 0x10)) {
            hit = coll_test_line(&from, &to, 0, d->owner, &query) != 0;
        }
    }
    if (hit) {
        normal = coll_hit_normal[0];
        vu0_normalize(&normal);
        d->velocity = vector_reflect_off_plane(d->velocity, coll_hit_normal[0]);
        d->velocity = vu0_scale_xyz(d->velocity, vu0_lit_x(0.02f));
        p->position = moved(vu0_resize_copy(coll_hit_normal[0], 0.055f), &coll_hit_point[0]);
        if (p->size < 200000.0f && !(d->flags & 8)) {
            p->size += p->size;
        }
        d->flags |= 8;
    } else {
        p->position = to;
    }
    if (d->flags & 8) {
        d->settled++;
        p->size -= ((f32)d->scale * 0.03125f * 270000.0f - (f32)d->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f * 1.25f;
        if (p->size <= 0.0f) {
        kill:
            particle_free(p);
            return;
        }
    } else {
        p->size += ((f32)d->scale * 0.03125f * 270000.0f - (f32)d->scale * 0.03125f * 30000.0f) / 15.0f * 1.2f;
    }
    alpha = (f32)d->age / 15.0f * 0.0064000003f + 0.08f;
    if (alpha < 0.0f) {
        alpha = 0.0f;
    }
    if (0.08f < alpha) {
        alpha = 0.08f;
    }
    if (d->flags & 8) {
        alpha /= (f32)d->settled / 7.0f + 1.0f;
    }
    p->color = (p->color & 0xFFFFFF) | ((s32)(alpha * 256.0f) << 24);
    d->velocity = rise(d->velocity);
    if (d->age > 21 || (d->flags & 8)) {
        d->velocity = scale_x(d->velocity, vu0_lit_x(0.95f));
        d->velocity = scale_y(d->velocity, vu0_lit_x(0.95f));
    }
    {
        u8 now = d->flags;
        direction = -1.0f;
        if (now & 1) {
            direction = 1.0f;
        }
        if (now & 8) {
            d->velocity = rise(d->velocity);
            d->phase += direction * -0.012f / (f32)d->settled;
        } else {
            d->phase += direction * -0.012f;
        }
    }
    if (1.0f < d->phase) {
        d->phase -= 1.0f;
    }
    if (d->phase < 0.0f) {
        d->phase += 1.0f;
    }
    p->spin = (s32)(d->phase * 256.0f);
}
