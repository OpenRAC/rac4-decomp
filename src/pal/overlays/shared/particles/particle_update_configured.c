/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
typedef struct {
    u8 pad0[0xF0];
    f32 angles[4];
} Owner;

typedef struct {
    vu0_q force;
    vu0_q minimum;
    vu0_q maximum;
    f32 sizeStep, spinStep, alphaStep, bounce, damping;
    f32 alphaMin, alphaMax;
    f32 colorStep[3], colorMin[3], colorMax[3];
    s32 flags;
    f32 sizeMin, sizeMax;
    Owner *owner;
} Config;

typedef struct {
    f32 velocity[3];
    Config *config;
    f32 alpha, spin;
    u8 frac[3], dir;
} Motion;

typedef struct {
    u8 pad0[4];
    s32 color;
    u8 spin, mode;
    s16 life;
    f32 size;
    vu0_q pos;
    Motion m;
} Particle;

extern vu0_q coll_hit_point;
extern vu0_q coll_hit_normal;
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Particle *, s32);
extern void vec_remove_along_axis(vu0_q *, vu0_q *, vu0_q *, f32);
extern vu0_q vector_limit_length(vu0_q, f32);
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);

typedef struct {
    vu0_q q;
} Vector;

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* Whether a is below b on any axis. */
static __inline__ s32 below(vu0_q a, vu0_q b) {
    s32 flags;

    __asm__("vsub.xyz $vf0, %1, %2\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tvnop\n\tcfc2 %0, $vi17"
            : "=r"(flags) : "j"(a), "j"(b));
    return flags & 0xE0;
}

static __inline__ void store(vu0_q *out, vu0_q v) {
    *out = v;
}

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void set_rows(vu0_q *rows, const f32 *rot, f32 *t) {
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q;

    q = vu0_call_c60(rot[0], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sa = t[0];
    ca = t[1];
    q = vu0_call_c60(rot[1], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sb = t[0];
    cb = t[1];
    ss = sa * sb;
    cs = ca * sb;
    q = vu0_call_c60(rot[2], vf15);
    t[0] = vec_x(q);
    t[1] = vec_x(__builtin_prot3w(q));
    sc = t[0];
    cc = t[1];
    vu0_store_unit(&rows[3]);
    rows[0] = make_row(cb * cc, cb * sc, -sb);
    rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa);
    rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb);
}

/* Whether a particle has faded out, reached its end or left its box. */
static __inline__ s32 finished(Particle *p, Motion *motion, Config *cfg) {
    s32 done = 0;

    if (motion->alpha <= 0.0f || timer_tick_short(&p->life) || below(p->pos, cfg->minimum) || below(cfg->maximum, p->pos)) {
        done = 1;
    }
    return (u8)done;
}

/* Moves a particle by the rules of its configuration: bounces, cycles colour and alpha, takes a force that can turn with
 * its owner, grows and spins; frees it when it has faded, reached its end or left its box. */
void particle_update_configured(Particle *particle) {
    Vector pos;
    vu0_q step, hit;
    vu0_q *at = &particle->pos;
    Motion *motion = &particle->m;
    Config *cfg = motion->config;
    f32 r, g, b;

    pos.q = vu0_add_xyz(*at, join(vu0_load_pair(motion->velocity[0], motion->velocity[1]), vu0_load_pair(motion->velocity[2], 0)));
    if ((cfg->flags & 1)) {
        if (coll_test_line(at, &pos.q, 4, particle, 0)) {
            vu0_q step2;

            store(&step, join(vu0_load_pair(motion->velocity[0], motion->velocity[1]), vu0_load_pair(motion->velocity[2], 0)));
            vec_remove_along_axis(&hit, &step, &coll_hit_normal, cfg->bounce);
            vec_unpack(motion->velocity, hit);
            step2 = vu0_resize_copy(coll_hit_normal, 0.055f);
            particle->pos = vu0_add_xyz(coll_hit_point, step2);
        } else {
            particle->pos = pos.q;
        }
    } else {
        particle->pos = pos.q;
    }

    if (cfg->flags & 2) {
        r = (f32)(((particle->color & 0xFF) * 256) | motion->frac[0]) / 65535.0f;
        g = (f32)((particle->color & 0xFF00) | motion->frac[1]) / 65535.0f;
        b = (f32)(((particle->color & 0xFF0000) / 256) | motion->frac[2]) / 65535.0f;
        if (motion->dir & 0x10) {
            r = r - cfg->colorStep[0] * 1.2f;
        } else {
            r = r + cfg->colorStep[0] * 1.2f;
        }
        if (motion->dir & 0x20) {
            g = g - cfg->colorStep[1] * 1.2f;
        } else {
            g = g + cfg->colorStep[1] * 1.2f;
        }
        if (motion->dir & 0x40) {
            b = b - cfg->colorStep[2] * 1.2f;
        } else {
            b = b + cfg->colorStep[2] * 1.2f;
        }
        if (cfg->colorMax[0] < r) {
            r = cfg->colorMax[0];
            if (cfg->flags & 0x100) motion->dir ^= 0x10;
        }
        if (r < cfg->colorMin[0]) {
            r = cfg->colorMin[0];
            if (cfg->flags & 0x10) motion->dir ^= 0x10;
        }
        if (cfg->colorMax[1] < g) {
            g = cfg->colorMax[1];
            if (cfg->flags & 0x200) motion->dir ^= 0x20;
        }
        if (g < cfg->colorMin[1]) {
            g = cfg->colorMin[1];
            if (cfg->flags & 0x20) motion->dir ^= 0x20;
        }
        if (cfg->colorMax[2] < b) {
            b = cfg->colorMax[2];
            if (cfg->flags & 0x400) motion->dir ^= 0x40;
        }
        if (b < cfg->colorMin[2]) {
            b = cfg->colorMin[2];
            if (cfg->flags & 0x40) motion->dir ^= 0x40;
        }
        motion->frac[0] = (s32)(r * 65535.0f) % 256;
        motion->frac[1] = (s32)(g * 65535.0f) % 256;
        motion->frac[2] = (s32)(b * 65535.0f) % 256;
        particle->color = ((s32)(r * 255.0f) & 0xFF) | (((s32)(g * 255.0f) & 0xFF) << 8) |
                   (((s32)(b * 255.0f) & 0xFF) << 16) | ((s32)(motion->alpha * 255.0f) << 24);
    } else if (cfg->flags & 4) {
        particle->color = (particle->color & 0xFFFFFF) | ((s32)(motion->alpha * 255.0f) << 24);
    }

    if (cfg->flags & 4) {
        if (motion->dir & 0x80) {
            motion->alpha = motion->alpha - cfg->alphaStep * 1.2f;
        } else {
            motion->alpha = motion->alpha + cfg->alphaStep * 1.2f;
        }
        if (motion->alpha > cfg->alphaMax) {
            motion->alpha = cfg->alphaMax;
            if (cfg->flags & 0x800) motion->dir ^= 0x80;
        }
        if (motion->alpha < cfg->alphaMin) {
            motion->alpha = cfg->alphaMin;
            if (cfg->flags & 0x80) motion->dir ^= 0x80;
        }
    }

    particle->spin = (s32)(motion->spin * 255.0f);

    if (cfg->flags & 8) {
        vu0_q velocity = join(vu0_load_pair(motion->velocity[0], motion->velocity[1]), vu0_load_pair(motion->velocity[2], 0));
        vu0_q force;

        if (cfg->flags & 0x8000) {
            f32 pair[4];
            vu0_q m[4];

            set_rows(m, cfg->owner->angles, pair);
            *(vu0_q *)pair = vu0_turn4(cfg->force, m);
            force = vu0_copy(*(vu0_q *)pair);
        } else {
            force = cfg->force;
        }
        vec_unpack(motion->velocity, vector_limit_length(vu0_add_xyz(velocity, force), cfg->damping));
    }
    particle->size += cfg->sizeStep * 1.2f;
    if (particle->size < cfg->sizeMin) {
        particle->size = cfg->sizeMin;
    }
    if (particle->size > cfg->sizeMax) {
        particle->size = cfg->sizeMax;
    }
    motion->spin += cfg->spinStep * 1.2f;
    if (finished(particle, motion, cfg)) {
        particle_free(particle);
    }
}
