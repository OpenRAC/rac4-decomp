/* cflags: -mvu0-use-vf0-vf2 -G16 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x34];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    s32 vars;
} Moby;

typedef struct Hero Hero;

typedef struct {
    u8 pad00[0x3C];
    void (*set_state)(Hero *, s32, s32, s32, s32);
} HeroOps;

struct Hero {
    u8 pad0000[0x14];
    HeroOps *methods;
    u8 pad0018[0xA0 - 0x18];
    vu0_q position;
    u8 pad00B0[0x2662 - 0xB0];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    Moby *moby;
};

typedef struct {
    u8 pad000[0x10];
    vu0_q position;
    vu0_q angle;
    u8 pad030[0x84 - 0x30];
    s16 moby_count;
    s16 has_start;
    u8 pad088[0xB4 - 0x88];
    s32 heap;
    u8 pad0B8[0xC0 - 0xB8];
    s32 red, green, blue;
    u8 pad0CC[4];
    f32 fog[4];
    u8 pad0E0[0x1F0 - 0xE0];
    Moby *mobys[1];
} State;

typedef struct {
    u8 pad00[0x10];
    s32 start;
} Memory;

typedef struct {
    u8 pad00[0xB0];
    f32 scale;
} View;

typedef struct {
    u8 pad00[8];
    Moby *moby;
    s32 state;
    u8 pad10[0x10];
} Held;

extern State level_load_state;
extern Memory memory_layout;
extern View D_L01_0023FF40;
extern Held dialog_state;
extern Hero *hero_list[];
extern s32 *hero_count_ptr;
extern s32 D_002212E0[4];
extern s32 D_0023A960[];
extern u8 D_002215D0[8];
extern f32 D_002212D0;
extern f32 level_fade_in_progress;
extern s32 D_L01_00222B70;
extern s32 D_002212F4;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;
extern s32 is_online_game;
extern s32 pending_game_state_pal;
extern void (*scripted_scene_end_callback)(s32);
extern s32 scripted_scene_end_callback_arg;

extern void screen_fade_to_black(s32, s32);
extern void voice_streams_stop_all(void *, s32, s32, s32, s32);
extern void view_instance_lists_reset(void);
extern void dma_buffer_reset(void);
extern void packet_buffer_set_level_size(void);
extern void level_chunk_unregister_classes(void);
extern void scene_callbacks_reset(void);
extern void view_load_fog_settings(s32);
extern void view_setup_projection(void);
extern void moby_delete_pal(Moby *);
extern void func_004E64E8(s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void hero_show_weapons(Hero *);
extern void hero_teleport(Hero *, void *, void *, s32, s32, s32, s32, s32);
extern void dialog_show_step(Moby *, s32, s32);
extern void music_set_active_track_value(s32);

/* Starts a level over: sound, colors and fog as at the start, the state's mobys removed, the heroes put on the ground
 * and to the start position, the held moby let go and a waiting callback run. */
void scripted_scene_end(void) {
    s32 i, j, k;

    if (D_002212D0 < 0.5f) {
        screen_fade_to_black(8, 0);
    } else {
        screen_fade_to_black(2, 0);
    }
    voice_streams_stop_all(D_002215D0, 0, 300, 0, 0);
    if (*hero_count_ptr >= 2) {
        view_instance_lists_reset();
    }
    memory_layout.start = level_load_state.heap;
    dma_buffer_reset();
    packet_buffer_set_level_size();
    level_chunk_unregister_classes();
    D_L01_00222B70 = 0;
    D_002212F4 = 0;
    for (i = 0; i < 4; i++) {
        D_002212E0[i] = 0;
        level_fade_in_progress = 0.0f;
    }
    scene_callbacks_reset();
    fog_color_red = level_load_state.red;
    fog_color_green = level_load_state.green;
    fog_color_blue = level_load_state.blue;
    fog_near_distance = level_load_state.fog[0];
    fog_far_distance = level_load_state.fog[1];
    fog_near_intensity = level_load_state.fog[2];
    fog_far_intensity = level_load_state.fog[3];
    view_load_fog_settings(0);
    D_L01_0023FF40.scale = 0.62f;
    view_setup_projection();
    for (j = 0; j < level_load_state.moby_count; j++) {
        Moby *moby = level_load_state.mobys[j];

        if (moby != 0) {
            moby->vars = 0;
            moby_delete_pal(moby);
            level_load_state.mobys[j] = 0;
        }
    }
    func_004E64E8(0);
    if (is_online_game == 0) {
        Hero *hero;

        for (k = 0, hero = hero_list[0]; k < 10; k++, hero = hero_list[k]) {
            if (hero != 0 && hero->moby != 0) {
                f32 lowest = 2.0f;
                f32 ground;

                hero->methods->set_state(hero, 0, 2, 0, 1);
                ground = collision_ground_height(hero->position, 0, 0, 0.5f, 32.0f);
                if (ground > lowest && __builtin_fabsf(vec_z(hero->position) - ground) < 4.5f) {
                    hero->position = vu0_set_z(hero->position, vu0_float_x(ground));
                }
                hero->f2662 = 0;
                hero_show_weapons(hero);
                if (level_load_state.has_start != 0) {
                    f32 floor = collision_ground_height(level_load_state.position, 0, 0, 0.5f, 32.0f);

                    if (floor > 2.0f && __builtin_fabsf(vec_z(level_load_state.position) - floor) < 2.0f) {
                        level_load_state.position = vu0_set_z(level_load_state.position, vu0_float_x(floor));
                    }
                    hero_teleport(hero, &level_load_state.position, &level_load_state.angle, 0, 1, 1, 0, 1);
                }
            }
        }
    }
    if (dialog_state.moby != 0) {
        dialog_state.moby->flags &= ~1;
        if (dialog_state.moby != 0) {
            Moby *moby = dialog_state.moby;
            s32 state = dialog_state.state;

            dialog_state.moby = 0;
            dialog_state.state = 0;
            dialog_show_step(moby, state, 1);
        }
    }
    music_set_active_track_value(0x19);
    if (scripted_scene_end_callback != 0 && D_0023A960[0] == 0 && pending_game_state_pal != 2 && pending_game_state_pal != 1) {
        scripted_scene_end_callback(scripted_scene_end_callback_arg);
        scripted_scene_end_callback = 0;
        scripted_scene_end_callback_arg = 0;
    }
}
