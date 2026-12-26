/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf7 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x1D];
    u8 owner;
    u8 pad1E;
    u8 kind;
    s16 timer;
} Effect189AVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 pad31[3];
    u16 mode_flags;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x10];
    Effect189AVars *vars;
    u8 padB0[8];
    void *parent;
    u8 padBC[4];
    vu0_q rows[3];
    vu0_q rot;
} Moby;

extern Moby *moby_spawn_pal(s32 classId, s32 size);

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void set_rows(Moby *m) {
    f32 *rot = (f32 *)&m->rot;
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;

    vu0_sin_cos(rot[0], t, vf15);
    sa = t[0];
    ca = t[1];
    vu0_sin_cos(rot[1], t, vf15);
    sb = t[0];
    cb = t[1];
    vu0_sin_cos(rot[2], t, vf15);
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    m->rows[0] = make_row(cb * cc, cb * sc, -sb);
    m->rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa);
    m->rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb);
}

/* Spawns an effect object (class 0x189A) at pos with no rotation and sets up its variables with
   the kind, owner, position and a timer of 833. */
Moby *effect_189a_spawn(vu0_q pos, s32 kind, s32 owner) {
    Moby *m = moby_spawn_pal(0x189A, 0x80);

    if (m != 0) {
        Effect189AVars *v = m->vars;

        m->f30 = 0x40;
        m->state = 0;
        m->parent = m;
        v->owner = owner;
        qzero_r(&m->rot);
        m->pos = pos;
        m->collision = 0;
        m->mode_flags |= 0x41;
        set_rows(m);
        *(vu0_q *)v = pos;
        v->kind = kind;
        v->timer = 0x341;
    }
    return m;
}
