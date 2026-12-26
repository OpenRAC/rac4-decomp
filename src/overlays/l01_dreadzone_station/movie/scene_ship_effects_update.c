/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x60];
    u32 color;
    u8 pad64[0xC0 - 0x64];
    vu0_q rows[3];
} Moby;
typedef struct {
    u8 pad00[0x74];
    s32 frame;
    u8 pad78[0x1F8 - 0x78];
    Moby *ship;
} ScriptedScene;
typedef struct {
    vu0_q row[4];
} Matrix;

extern ScriptedScene scripted_scene;
s32 scene_ship_effects_last_frame = -1;
f32 scene_ship_thrust = 0;
extern s32 draw_callbacks;

extern void scene_screen_get_joint_matrix(Matrix *, Moby *, s32);
extern f32 math_sin(f32);
extern s32 color_mix(s32, s32, f32);
extern void *particle_type_59_spawn(vu0_q *, s32, s32, s32, s32, f32, f32, s32, s32, s32, f32, s32, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void ship_engine_sparks_spawn(vu0_q, vu0_q *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void ship_engine_flames_draw(void *);

static inline s32 frame_of(const ScriptedScene *arena)
{
    return arena->frame;
}

/* Once a frame: the four lamps of the ship, two and two in turn, the spray of its two engines while they burn, and its trail. */
void scene_ship_effects_update(void)
{
    ScriptedScene *scene = &scripted_scene;
    vu0_q place[4];
    vu0_q found[4];
    vu0_q at;
    vu0_q *m;
    vu0_q *rows;
    Moby *ship;
    f32 phase;
    f32 glow;
    s32 frame;
    vu0_q zw;
    vu0_q row;

    if (scene->frame == scene_ship_effects_last_frame) return;
    scene_ship_effects_last_frame = scene->frame;
    ship = scene->ship;
    ship->color = 0x80808080;
    m = place;
    scene_screen_get_joint_matrix((Matrix *)found, ship, 0);
    *(Matrix *)place = *(Matrix *)found;
    phase = (f32)(scene->frame % 60) / 60.0f;
    glow = (math_sin((phase - 0.5f) * 3.1415927f * 2.0f) + 1.0f) * 0.5f;
    phase += 0.5f;
    zw = vu0_pair_const_q(0x40266666, 0x3F800000);
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0x3F333333, 0x3F0CCCCD), zw), m);
    at = found[0];
    particle_type_59_spawn(&at, 0, color_mix(0x60202080, 0x80808080, glow), -1, 1, 105000.0f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0xC0066666, 0xBF0CCCCD), zw), m);
    at = found[0];
    particle_type_59_spawn(&at, 0, color_mix(0x60202080, 0x80808080, glow), -1, 1, 105000.0f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    if (phase > 1.0f) phase -= 1.0f;
    glow = (math_sin((phase - 0.5f) * 3.1415927f * 2.0f) + 1.0f) * 0.5f;
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0x3F333333, 0xBF0CCCCD), zw), m);
    at = found[0];
    particle_type_59_spawn(&at, 0, color_mix(0x60202080, 0x80808080, glow), -1, 1, 105000.0f * 1.2f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    found[0] = vu0_turn4(vu0_join(vu0_pair_const_q(0xC0066666, 0x3F0CCCCD), zw), m);
    at = found[0];
    particle_type_59_spawn(&at, 0, color_mix(0x60202080, 0x80808080, glow), -1, 1, 105000.0f * 1.2f, 0.15f, 2, 0, -1, 1.0f, 0, 0);
    frame = scene->frame;
    if ((frame >= 11 && frame <= 14) || (frame >= 26 && frame <= 31) || (frame >= 36 && frame <= 44) || frame >= 51) {
        rows = found;
        moby_joint_world_position(ship, 4, &at);
        row = ship->rows[0]; /* FAKEMATCH: a stand-in for the row; set twice, it leaves local-alloc and global-alloc gives it $v1. */
        found[0] = row;
        found[1] = ship->rows[1];
        found[2] = ship->rows[2];
        ship_engine_sparks_spawn(at, rows);
        moby_joint_world_position(ship, 5, &at);
        row = ship->rows[0]; /* FAKEMATCH: a stand-in for the row; set twice, it leaves local-alloc and global-alloc gives it $v1. */
        found[0] = row;
        found[1] = ship->rows[1];
        found[2] = ship->rows[2];
        ship_engine_sparks_spawn(at, rows);
    }
    if (frame_of(&scripted_scene) >= 11) {
        if (scripted_scene.frame >= 51) {
            scene_ship_thrust = 1.0f;
        } else {
            scene_ship_thrust = (f32)(scripted_scene.frame - 10) / 40.0f;
        }
        callback_list_append(&draw_callbacks, ship_engine_flames_draw, ship);
    }
}
