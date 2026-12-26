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
    u8 f9;
} Particle;

typedef struct {
    u8 pad0[0xE];
    u8 fE;
} Desc;

typedef struct {
    u8 pad0[0x184];
    Desc *f184;
} Defs;

typedef struct {
    u8 pad0[0x70];
    s32 f70;
    u8 pad74[0x17C];
    Emitter *f1F0;
    u8 pad1F4[4];
    Emitter *f1F8;
} Scene;

extern s32 D_002204F8;
extern Scene scripted_scene;
extern Defs particle_texture_table;
extern DrawContext quad_corners;
extern f32 rand_range_pal(f32 low, f32 high);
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

/* Throws the particles of the emitter's two exhausts: ten sparks and four puffs of smoke each. */
void scene_moby_exhaust_spawn(void *object)
{
    Emitter *emitter;
    Matrix m;
    vu0_q tmp[1];
    vu0_q center;
    s32 acc;

    if (scripted_scene.f70 == 0xB) {
        emitter = scripted_scene.f1F8;
    } else {
        emitter = scripted_scene.f1F0;
    }
    if (emitter != 0) {
        f32 side;
        s32 i, j;

        side = 1.5f;
        for (i = 0; i < 2; i++) {
            side -= (f32)(i * 2) * 1.5f;
            moby_joint_world_matrix_pal(emitter, 3, m.m);
            tmp[0] = vu0_turn4_acc(pack(xy(-5.8f, side), z_word(0x3E99999A)), m.m, &acc);
            center = add_xyzw(tmp[0], emitter->pos);

            for (j = 0; j < 10; j++) {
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
                    part->f9 = 0xF2;
                }
            }

            for (j = 0; j < 4; j++) {
                vu0_q pos, vel;
                f32 x, z;
                Particle *part;

                x = rand_range_pal(-0.5f, 0.5f);
                z = rand_range_pal(-1.3f, 1.3f);
                tmp[0] = vu0_turn4_acc(pack(xy(0.0f, x), vu0_z_float_q(z)), m.m, &acc);
                pos = add_xyzw(center, tmp[0]);
                vel = pack(xy_words(0xBD75C290, 0), z_word(0));
                tmp[0] = vu0_turn4_acc(vel, m.m, &acc);
                vel = tmp[0];
                part = particle_spawn_size_color_blend(&pos, &vel, rand_int_pal(0x46, 0x64), 1, 0x80305070, 0x303030, 210000.0f, 420000.0f,
                                     0.0f, 1);
                if (part != 0) {
                    part->blend_mode = 0x48;
                    part->texture = particle_texture_table.f184->fE;
                    part->f9 = 0xF2;
                }
            }
        }
    }
}
