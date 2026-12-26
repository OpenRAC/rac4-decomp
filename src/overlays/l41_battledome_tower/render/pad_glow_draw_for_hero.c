/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    f32 u, v;
} Uv;

typedef struct {
    vu0_q pos[4];
    u32 col[4];
    Uv uv[4];
    u64 a70;
    u64 a78;
    u64 a80;
    u64 a88;
} Quad;

typedef struct {
    vu0_q r[3];
} Rows;

typedef struct {
    u8 pad0[0x14];
    void *methods;
    u8 pad18[0x266D - 0x18];
    u8 is_local;
} Hero;

typedef struct {
    u8 pad0[0x4C];
    s32 (*get_player_index)(Hero *);
} HeroMethods;

typedef struct {
    u8 pad0[0x34];
    f32 ring;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x8C];
    Vars *vars;
    u8 padB0[0x10];
    Rows rows;
} Moby;

s32 pad_glow_blend_a = 0;
s32 pad_glow_blend_b = 2;
s32 pad_glow_blend_c = 0;
s32 pad_glow_blend_d = 1;
s32 pad_glow_texture = 0x13;
u32 pad_glow_quad_colors[2] = { 0x50001040, 0x50A00000 };
f32 pad_glow_base_height = 1.0f;
f32 pad_glow_layer_spacing = 0.05f;
extern f32 pad_view_flash_fades[2];
extern Uv pad_glow_uvs[];

extern u64 texture_cache_get_tex0(s32, s32);
extern s32 color_mix(s32, s32, f32);
extern void pad_ring_draw_quads(void *, s32, void *, s32, void *);

/* One row of a matrix with 0 in w. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Three angles to the rows of a matrix. */
static __inline__ void euler_basis(vu0_q *rows, const f32 *rot) {
    f32 t[2];
    f32 sa, ca, sb, cb, sc, cc, ss, cs;
    s32 vf15;
    vu0_q q0, q1, q2;

    q0 = vu0_call_c60(rot[0], vf15);
    q1 = vu0_call_c60(rot[1], vf15);
    q2 = vu0_call_c60(rot[2], vf15);
    t[0] = vec_x(q0);
    t[1] = vec_x(__builtin_prot3w(q0));
    sa = t[0];
    ca = t[1];
    t[0] = vec_x(q1);
    t[1] = vec_x(__builtin_prot3w(q1));
    sb = t[0];
    cb = t[1];
    t[0] = vec_x(q2);
    t[1] = vec_x(__builtin_prot3w(q2));
    sc = t[0];
    cc = t[1];
    ss = sa * sb;
    cs = ca * sb;
    rows[0] = make_row(cb * cc, cb * sc, -sb);
    rows[1] = make_row(cc * ss - ca * sc, ca * cc + ss * sc, cb * sa);
    rows[2] = make_row(cs * cc + sa * sc, -cc * sa + cs * sc, ca * cb);
}

static __inline__ void copy_rows(vu0_q *dst, const vu0_q *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

static __inline__ void set_floats(f32 *v, f32 x, f32 y, f32 z, f32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

static __inline__ void raise_x(vu0_q *v, vu0_q x) {
    *v = vu0_set_x(*v, x);
}

/* Set the x lane of a vector in memory. */
static __inline__ void set_x_of(vu0_q *v, f32 x) {
    vu0_q r = *v;

    raise_x(&r, vu0_float_x(x));
    *v = r;
}

/* Move a vector up by the x lane of z. */
static __inline__ void raise(vu0_q *v, const vu0_q *z) {
    vu0_q r = *v;

    r = vu0_add_z(r, *z);
    *v = r;
}

static __inline__ void add_z_to(vu0_q *v, vu0_q z) {
    raise(v, &z);
}

/* The four selectors and the fixed value of a blend equation. */
static __inline__ u64 blend(u64 a, u64 b, u64 c, u64 d, u64 fix) {
    return a | (b << 2) | (c << 4) | (d << 6) | (fix << 32);
}

static __inline__ f32 max_f(f32 x, f32 lo) {
    return x < lo ? lo : x;
}

/* Draws four quads around a pad's position, fading and growing with its ring value, and for the
   given hero sets a per-view value, probably a screen flash. */
void pad_glow_draw_for_hero(Moby *moby, Hero *hero) {
    Quad quads[4];
    vu0_q matrix[4];
    vu0_q ring[3];
    f32 rot[4];
    Vars *vars = moby->vars;
    f32 fade, flare;
    s32 n, m, k;

    for (n = 3; n != -1; n--) {
        for (m = 3; m != -1; m--)
            ;
    }
    copy_rows(matrix, moby->rows.r);
    matrix[3] = moby->pos;
    for (k = 0; k < 4; k++) {
        quads[k].a78 = texture_cache_get_tex0(pad_glow_texture, 1);
        quads[k].a80 = 0xFF9000000260UL;
        quads[k].a70 = 0;
        quads[k].a88 = blend(pad_glow_blend_a, pad_glow_blend_b, pad_glow_blend_c, pad_glow_blend_d, 0x80);
    }

    fade = (1.95f - vars->ring) * 2.0f;
    fade = fade > 1.0f ? 1.0f : fade;
    fade = fade < 0.0f ? 0.0f : fade;
    flare = 0.1f;
    if (vars->ring < 1.15f) {
        f32 over;
        f32 start;

        over = 1.15f - vars->ring;
        over = max_f(over, 0.0f);
        start = ratio(0.2f - vars->ring, 0.2f);
        start = max_f(start, 0.0f);
        if (hero != 0 && hero->is_local != 0) {
            s32 id = ((HeroMethods *)hero->methods)->get_player_index(hero);

            /* FAKEMATCH: both arms are the same; the test leaves no code but ends the basic block, and it keeps moby in a saved register over the calls */
            if (moby != 0) {
                pad_view_flash_fades[id] = start;
            } else {
                pad_view_flash_fades[id] = start;
            }
        }
        flare = over + 0.1f;
    }

    {
        s32 i, j;

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                quads[i].uv[j].u = pad_glow_uvs[j].u;
                quads[i].uv[j].v = pad_glow_uvs[j].v;
                quads[i].col[j] = pad_glow_quad_colors[i != 0];
                quads[i].col[j] = color_mix(quads[i].col[j] & 0xFFFFFF, quads[i].col[j], fade);
                vu0_store_axis(&quads[i].pos[j]);
                {
                    f32 ring_now = vars->ring;
                    f32 radius;

                    /* FAKEMATCH: both arms are the same and the test leaves no code; it ends the basic block there, and the scheduler does not move loads across it, as on the disc */
                    if (i < 2) {
                        f32 more;

                        if (i != 0) {
                            more = 0.01f;
                        } else {
                            more = 0.0f;
                        }
                        radius = ring_now + more;
                    } else {
                        f32 more;

                        if (i != 0) {
                            more = 0.01f;
                        } else {
                            more = 0.0f;
                        }
                        radius = ring_now + more;
                    }
                    set_x_of(&quads[i].pos[j], radius);
                }
                if (j & 1) {
                    switch (i) {
                    case 0:
                        add_z_to(&quads[0].pos[j], vu0_float_x(pad_glow_base_height + flare));
                        break;
                    case 1:
                        add_z_to(&quads[1].pos[j], vu0_float_x(pad_glow_base_height + pad_glow_layer_spacing));
                        break;
                    case 2:
                        add_z_to(&quads[2].pos[j], vu0_float_x(pad_glow_base_height - flare * 0.8f + pad_glow_layer_spacing));
                        break;
                    case 3:
                        add_z_to(&quads[i].pos[j], vu0_float_x(pad_glow_base_height + flare * 0.8f + pad_glow_layer_spacing));
                        break;
                    }
                } else {
                    switch (i) {
                    case 0:
                        add_z_to(&quads[0].pos[j], vu0_float_x(pad_glow_base_height - flare));
                        break;
                    case 1:
                        add_z_to(&quads[1].pos[j], vu0_float_x(pad_glow_base_height - pad_glow_layer_spacing));
                        break;
                    case 2:
                        add_z_to(&quads[2].pos[j], vu0_float_x(pad_glow_base_height - flare * 0.8f - pad_glow_layer_spacing));
                        break;
                    case 3:
                        add_z_to(&quads[i].pos[j], vu0_float_x(pad_glow_base_height + flare * 0.8f - pad_glow_layer_spacing));
                        break;
                    }
                }
            }
        }
    }

    set_floats(rot, 0.0f, 0.0f, 0.19634954f, 0.0f);
    euler_basis(ring, rot);
    pad_ring_draw_quads(quads, 4, ring, 0x20, matrix);
}
