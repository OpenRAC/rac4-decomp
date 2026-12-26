/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0x70];
    s32 state;
    u8 pad74[0x1F0 - 0x74];
    Moby *exhaust_moby;
    u8 pad1F4[4];
    Moby *alternate_exhaust_moby;
} ScriptedScene;

typedef struct {
    u8 pad00[2];
    u8 sprite;
    u8 blend;
    u8 pad04[5];
    u8 f9;
} Part;

typedef struct {
    u8 pad00[0x184];
    u8 *f184;
} Sprites;

extern ScriptedScene scripted_scene;
extern s32 D_00220438;
extern u8 quad_corners[4];
extern Sprites particle_texture_table;

extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern void gs_set_blend_mode(u8 *, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern Part *particle_type_61_spawn(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern Part *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, s32, f32, f32, f32);

/* Throws ten sparks and four puffs of smoke from each side of the arena's marked moby, turned with its third bone. */
void scene_moby_exhaust_spawn(void) {
    Moby *moby = scripted_scene.state == 0xB ? scripted_scene.alternate_exhaust_moby : scripted_scene.exhaust_moby;
    s32 i, j;
    f32 side;

    if (moby != 0) {
        side = 1.5f;
        for (i = 0; i < 2; i++) {
            vu0_q m[4];
            vu0_q v[5], center;
            s32 acc;

            side -= (i * 2) * 1.5f;
            moby_joint_world_matrix(moby, 3, m);
            {
                u64 xy = vu0_xy_floats(-5.8f, side);
                v[0] = vu0_turn4(vu0_join(xy, vu0_zw_const(0x3E99999A)), m);
            }
            center = vu0_sum(v[0], moby->position);
            for (j = 9; j >= 0; j--) {
                f32 a, b;
                Part *part;

                a = rand_range(-0.5f, 0.5f);
                b = rand_range(-1.3f, 1.3f);
                v[0] = vu0_turn4_acc(vu0_join(vu0_xy_mixed(0.0f, a), vu0_z_float_q(b)), m, &acc);
                v[2] = vu0_join(vu0_xy_const_pair(0xBE088889, 0), vu0_z_const(0));
                v[1] = vu0_sum(center, v[0]);
                v[0] = vu0_turn4_acc(v[2], m, &acc);
                v[2] = v[0];
                D_00220438 |= 1;
                gs_set_blend_mode(quad_corners, 1, 1, 1);
                part = particle_type_61_spawn(&v[1], &v[2], rand_int(0xF, 0x28), 0xFF404050, 0x1E, 0xFF, 0xFF, 105000.0f, 0.0f, 0.0f, 2);
                if (part != 0) {
                    part->f9 = 0xF2;
                }
            }
            for (j = 3; j >= 0; j--) {
                f32 a, b;
                Part *part;

                a = rand_range(-0.5f, 0.5f);
                b = rand_range(-1.3f, 1.3f);
                v[0] = vu0_turn4_acc(vu0_join(vu0_xy_mixed(0.0f, a), vu0_z_float_q(b)), m, &acc);
                v[4] = vu0_join(vu0_xy_const_pair(0xBD4CCCCE, 0), vu0_z_const(0));
                v[3] = vu0_sum(center, v[0]);
                v[0] = vu0_turn4_acc(v[4], m, &acc);
                v[4] = v[0];
                part = particle_spawn_size_color_blend(&v[3], &v[4], rand_int(0x46, 0x64), 1, 0x80305070, 0x303030, 1, 210000.0f, 420000.0f, 0.0f);
                if (part != 0) {
                    part->blend = 0x48;
                    part->sprite = particle_texture_table.f184[0xE];
                    part->f9 = 0xF2;
                }
            }
        }
    }
}
