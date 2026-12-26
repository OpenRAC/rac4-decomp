/* cflags: -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q *m;
    s32 *colors;
    void *tex;
} DrawContext;

typedef struct {
    vu0_q m[4];
} Matrix;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x38];
    Matrix *matrix;
    u8 pad5C[0xD];
    u8 fade;
} ExhaustEmitter;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 blend_mode;
    u8 pad4[5];
    u8 f9;
} Particle;

typedef struct {
    u8 pad0[0xE];
    u8 fE;
} ParticleTextureList;

typedef struct {
    u8 pad0[0x184];
    ParticleTextureList *f184;
} ParticleTextureLists;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x178];
    ExhaustEmitter *exhaust_emitter;
} LevelLoadState;

s32 emitter_exhaust_statics_built = 0;
extern s32 D_00220A58;
extern LevelLoadState level_load_state;
extern ParticleTextureLists particle_texture_lists;
extern DrawContext D_00221270;
extern u8 D_003D0090[8];
extern f32 rand_range_pal(f32 low, f32 high);
extern s32 rand_int_pal(s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void gs_set_texture_pal(void *context, s32 texture);
extern void draw_buffers_submit_quad_pal(void *context, s32 flags);
extern void copy_aligned(void *, const void *, u32);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern void *particle_spawn_falling_puff_pal(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, f32 f0, f32 f1, f32 f2, s32 a7);

static __inline__ vu0_q xy_words(u32 x, u32 y)
{
    return vu0_xy_const(x, y);
}

static __inline__ vu0_q z_word(u32 z)
{
    return vu0_z_const(z);
}

static __inline__ vu0_q xy(f32 x, f32 y)
{
    return vu0_xy_mixed(x, y);
}

static __inline__ vu0_q pack(vu0_q xy, vu0_q zw)
{
    return vu0_join(xy, zw);
}

static __inline__ vu0_q add_xyzw(vu0_q a, vu0_q b)
{
    vu0_q r;
    __asm__("vadd.xyzw %0, %1, %2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void draw_quad(const void *source)
{
    gs_set_blend_mode(&D_00221270, 1, 1, 1);
    copy_aligned(D_00221270.tex, source, 0x20);
    gs_set_texture_pal(&D_00221270, 0xC);
    draw_buffers_submit_quad_pal(&D_00221270, 1);
}

#define VERT(i, v)                        \
    tmp[0] = vu0_turn4_acc(v, m.m, &acc); \
    D_00221270.m[i] = tmp[0]

static __inline__ void translate(vu0_q offset)
{
    D_00221270.m[0] = add_xyzw(D_00221270.m[0], offset);
    D_00221270.m[1] = add_xyzw(D_00221270.m[1], offset);
    D_00221270.m[2] = add_xyzw(D_00221270.m[2], offset);
    D_00221270.m[3] = add_xyzw(D_00221270.m[3], offset);
}

static __inline__ s32 fade(s32 color, f32 amount)
{
    return ((s32)((color >> 24) * amount) << 24) | (color & 0xFFFFFF);
}

#define RANDOM_COLORS(color)                                            \
    D_00221270.colors[0] = fade(color, func_00472EB8(0.0f, 0.3f)); \
    D_00221270.colors[1] = fade(color, func_00472EB8(0.0f, 0.3f)); \
    D_00221270.colors[2] = color; \
    D_00221270.colors[3] = color

/* Draw the two exhausts of the emitter: three kinds of particles each and the five quads of the flame. */
void emitter_exhaust_draw(void *unused)
{
    ExhaustEmitter *emitter;
    vu0_q *src;
    Matrix m;
    vu0_q tmp[1];
    vu0_q center;
    s32 acc;

    if (emitter_exhaust_statics_built == 0) {
        s32 n;

        for (n = 44; n != -1; n--) {
        }
        emitter_exhaust_statics_built = 1;
    }
    emitter = level_load_state.exhaust_emitter;
    if (emitter != 0) {
        f32 side;
        f32 scale;
        s32 i, j;

        const u8 *source = D_003D0090;

        side = 1.5f;
        scale = 1.0f;
        for (i = 0; i < 2; i++) {
            side -= (f32)(i * 2) * 1.5f;
            src = emitter->matrix->m;
            m.m[0] = src[0];
            m.m[1] = src[1];
            m.m[2] = src[2];
            m.m[3] = src[3];
            tmp[0] = vu0_turn4_acc(pack(xy(side, -20.01f), z_word(0x3F800000)), m.m, &acc);
            center = add_xyzw(tmp[0], emitter->pos);

            for (j = 0; j < 15; j++) {
                vu0_q pos, vel;
                f32 x, z;
                Particle *part;

                x = rand_range_pal(-0.5f, 0.5f);
                z = rand_range_pal(-1.6f, 1.6f);
                tmp[0] = vu0_turn4_acc(pack(xy(x, 0.0f), vu0_z_float_q(z)), m.m, &acc);
                pos = add_xyzw(center, tmp[0]);
                vel = pack(xy_words(0, 0x3F4CCCCE), z_word(0));
                tmp[0] = vu0_turn4_acc(vel, m.m, &acc);
                vel = tmp[0];
                D_00220A58 |= 1;
                gs_set_blend_mode(&D_00221270, 1, 1, 1);
                part = particle_spawn_size_color_blend(&pos, &vel, 0x11, 1, 0x80203080, 0x404040, 210000.0f, 42000.0f, 0.0f, 6);
                if (part != 0) {
                    part->blend_mode = 0x48;
                    part->f9 = 0xF4;
                }
            }

            for (j = 0; j < 10; j++) {
                vu0_q pos, vel;
                f32 x, z;
                Particle *part;

                x = rand_range_pal(-1.0f, 1.0f);
                z = rand_range_pal(-1.6f, 1.6f);
                tmp[0] = vu0_turn4_acc(pack(xy(x, 0.0f), vu0_z_float_q(z)), m.m, &acc);
                pos = add_xyzw(center, tmp[0]);
                vel = pack(xy_words(0, 0x3CA3D70B), z_word(0));
                D_00220A58 |= 1;
                tmp[0] = vu0_turn4_acc(vel, m.m, &acc);
                vel = tmp[0];
                gs_set_blend_mode(&D_00221270, 1, 1, 1);
                part = particle_spawn_falling_puff_pal((s32)&pos, (s32)&vel, rand_int_pal(0xF, 0x28), 0xFF404050, 0x1E, 0xFF, 0xFF,
                                         63000.004f, 0.0f, 0.0f, 2);
                if (part != 0) {
                    part->f9 = 0xF2;
                }
            }

            for (j = 0; j < 4; j++) {
                vu0_q pos, vel;
                f32 x, z;
                Particle *part;

                x = rand_range_pal(-1.0f, 1.0f);
                z = rand_range_pal(-1.6f, 1.6f);
                tmp[0] = vu0_turn4_acc(pack(xy(x, 0.0f), vu0_z_float_q(z)), m.m, &acc);
                pos = add_xyzw(center, tmp[0]);
                vel = pack(xy_words(0, 0), z_word(0));
                tmp[0] = vu0_turn4_acc(vel, m.m, &acc);
                vel = tmp[0];
                part = particle_spawn_size_color_blend(&pos, &vel, rand_int_pal(0x46, 0x64), 1, 0xFF305070, 0x303030, 210000.0f, 420000.0f,
                                     0.0f, 1);
                if (part != 0) {
                    if (level_load_state.f74 & 1) {
                        part->blend_mode = 0x48;
                    } else {
                        part->blend_mode = 0x44;
                    }
                    part->texture = particle_texture_lists.f184->fE;
                    part->f9 = 0xF2;
                }
            }

            {
                s32 color;
                f32 len, len2;

                color = 0xFF4080FF;
                if (emitter->fade != 0) {
                    color = ((0x80 - emitter->fade) << 25) | 0x4080FF;
                }
                len = scale * -8.0f;

                /* bottom */
                VERT(0, pack(xy(-0.75f, len), z_word(0x3F800000)));
                VERT(1, pack(xy(0.75f, len), z_word(0x3F800000)));
                VERT(2, pack(xy_words(0xBF400000, 0), z_word(0x40000000)));
                VERT(3, pack(xy_words(0x3F400000, 0), z_word(0x40000000)));
                translate(center);
                RANDOM_COLORS(color);
                draw_quad(source);

                /* left */
                VERT(0, pack(xy(-0.5f, len), z_word(0x40000000)));
                VERT(1, pack(xy(-0.5f, len), z_word(0xC0000000)));
                VERT(2, pack(xy_words(0xBF400000, 0), z_word(0x40000000)));
                VERT(3, pack(xy_words(0xBF400000, 0), z_word(0xC0000000)));
                translate(center);
                RANDOM_COLORS(color);
                draw_quad(source);

                /* right */
                VERT(0, pack(xy(0.5f, len), z_word(0x40000000)));
                VERT(1, pack(xy(0.5f, len), z_word(0xC0000000)));
                VERT(2, pack(xy_words(0x3F400000, 0), z_word(0x40000000)));
                VERT(3, pack(xy_words(0x3F400000, 0), z_word(0xC0000000)));
                translate(center);
                RANDOM_COLORS(color);
                draw_quad(source);

                /* back */
                VERT(0, pack(xy(-0.75f, len), z_word(0xBF800000)));
                VERT(1, pack(xy(0.75f, len), z_word(0xBF800000)));
                VERT(2, pack(xy_words(0xBF400000, 0), z_word(0xC0000000)));
                VERT(3, pack(xy_words(0x3F400000, 0), z_word(0xC0000000)));
                translate(center);
                RANDOM_COLORS(color);
                draw_quad(source);

                /* end cap */
                len2 = scale * -2.0f;
                VERT(0, pack(xy(-0.75f, len2), z_word(0x40000000)));
                VERT(1, pack(xy(0.75f, len2), z_word(0x40000000)));
                VERT(2, pack(xy(-0.75f, len2), z_word(0xC0000000)));
                VERT(3, pack(xy(0.75f, len2), z_word(0xC0000000)));
                translate(center);
                D_00221270.colors[0] = color;
                D_00221270.colors[1] = color;
                D_00221270.colors[2] = color;
                D_00221270.colors[3] = color;
                draw_quad(source);
            }
        }
    }
}
