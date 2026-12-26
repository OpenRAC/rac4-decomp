/* cflags: -G16 -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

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
} Emitter;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 blend_mode;
    u8 pad4[5];
    u8 layer;
} Particle;

typedef struct {
    u8 pad0[0xE];
    u8 fE;
} Desc;

typedef struct {
    u8 pad0[0x184];
    Desc *f184;
} Defs;

extern s32 D_002204F8;
extern Defs particle_texture_table;
extern DrawContext quad_corners;
extern s32 draw_camera;
extern f32 rand_range_pal(f32 low, f32 high);
extern s32 effect_sphere_is_visible(void *, vu0_q *, f32, f32);
extern s32 rand_int_pal(s32, s32);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern void moby_joint_world_matrix_pal(void *, s32, vu0_q *);
extern void *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);
extern void *func_L00_0061AB40(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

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

/* Throws the particles of an emitter's two exhausts while they are in view: eight sparks and a puff of smoke each. */
void moby_exhaust_bursts_spawn(Emitter *emitter)
{
    Matrix m;
    vu0_q tmp[1];
    vu0_q center;
    s32 acc;

    if (emitter != 0) {
        f32 side;
        f32 back;
        s32 i, j;

        back = -6.0f;
        side = 1.5f;
        for (i = 0; i < 2; i++) {
            side -= (f32)i * 3.0f;
            moby_joint_world_matrix_pal(emitter, 3, m.m);
            center = pack(xy(back, side), z_word(0x3E99999A));
            tmp[0] = vu0_turn4_acc(center, m.m, &acc);
            center = tmp[0];
            center = add_xyzw(center, emitter->pos);
            if (effect_sphere_is_visible(&draw_camera, &center, 128.0f, 2.0f) != 1) {
                return;
            }

            for (j = 0; j < 8; j++) {
                vu0_q pos, vel;
                f32 x, z;
                Particle *part;

                x = rand_range_pal(-0.5f, 0.5f);
                z = rand_range_pal(-1.3f, 1.3f);
                tmp[0] = vu0_turn4_acc(pack(xy(0.0f, x), vu0_z_float_q(z)), m.m, &acc);
                pos = add_xyzw(center, tmp[0]);
                vel = pack(xy_words(0xBE23D70B, 0), z_word(0));
                D_002204F8 |= 1;
                tmp[0] = vu0_turn4_acc(vel, m.m, &acc);
                vel = tmp[0];
                gs_set_blend_mode(&quad_corners, 1, 1, 1);
                part = func_L00_0061AB40(&pos, &vel, rand_int_pal(0xF, 0x28), 0xFF404050, 0x1E, 0xFF, 0xFF,
                                         105000.0f, 0.0f, 0.0f, 2);
                if (part != 0) {
                    part->layer = 0xF2;
                }
            }

            for (j = 0; j < 1; j++) {
                vu0_q pos, vel;
                f32 x, z;
                Particle *part;

                x = rand_range_pal(-0.3f, 0.3f);
                z = rand_range_pal(-1.0f, 1.0f);
                tmp[0] = vu0_turn4_acc(pack(xy(0.0f, x), vu0_z_float_q(z)), m.m, &acc);
                pos = add_xyzw(center, tmp[0]);
                vel = pack(xy_words(0xBD75C290, 0), z_word(0));
                tmp[0] = vu0_turn4_acc(vel, m.m, &acc);
                vel = tmp[0];
                part = particle_spawn_size_color_blend(&pos, &vel, rand_int_pal(0xF, 0x19), 1, 0x80305070, 0x303030, 147000.0f, 315000.0f,
                                     0.0f, 1);
                if (part != 0) {
                    part->blend_mode = 0x48;
                    part->texture = particle_texture_table.f184->fE;
                    part->layer = 0xF2;
                }
            }
        }
    }
}
