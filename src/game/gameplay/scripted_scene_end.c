/* cflags: -G16 -mvu0-use-vf0-vf15 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    void (*set_state)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0x88];
    vu0_q position;
    u8 padB0[0x2662 - 0xB0];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    s32 moby;
};

typedef struct {
    u8 pad0[0xAC];
    s32 fAC;
} Object;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    vu0_q turn;
    u8 pad30[0x54];
    s16 count;
    s16 move;
    u8 pad88[0x2C];
    s32 fB4;
    u8 padB8[8];
    u8 red;
    u8 padC1[3];
    u8 green;
    u8 padC5[3];
    u8 blue;
    u8 padC9[7];
    f32 fog_near;
    f32 fog_far;
    f32 near_fog_amount;
    f32 far_fog_amount;
    u8 padE0[0x110];
    Object *objects[1];
} ScriptedScene;

typedef struct {
    u8 pad0[0xB0];
    f32 scale;
} View;

typedef struct {
    u8 pad0[8];
    u8 *tree;
    void *branch;
    u8 pad10[0x10];
} Talk;

extern f32 D_002211D0;
extern s32 D_002214D0[4];
extern s32 *hero_count_ptr;
extern ScriptedScene level_load_state;
extern s32 D_0023AB10[];
extern s32 D_002211E0[4];
extern s32 level_fade_in_progress;
extern s32 D_002211F0;
extern s32 D_002211F4;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;
extern View view_render_params;
extern s32 is_online_game;
extern Hero *hero_list[];
extern Talk dialog_state;
extern void (*scripted_scene_end_callback)(s32);
extern s32 D_0023A860[];
extern s32 pending_game_state;
extern s32 scripted_scene_end_callback_arg;

extern void screen_fade_to_black(s32, s32);
extern s32 voice_streams_stop_all(void *, s32, s32, void *, void *);
extern void view_instance_lists_reset(void);
extern void dma_buffer_reset(void);
extern void packet_buffer_set_level_size(void);
extern void level_chunk_unregister_classes(void);
extern void scene_callbacks_reset(void);
extern void view_load_fog_settings(s32);
extern void view_setup_projection(void);
extern void moby_delete(void *);
extern void func_004E55C0(s32);
extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void hero_show_weapons(Hero *);
extern void hero_teleport(Hero *, vu0_q *, vu0_q *, s32, s32, s32, s32, s32);
extern void dialog_show_step(void *, void *, s32);
extern void music_set_active_track_value(s32);

/* Ends the in-engine scene: fades, restores the saved fog and view, removes the scene's objects, puts
   the heroes back on the ground and runs any pending completion callback. */
void scripted_scene_end(void) {
    s32 i;
    s32 j;
    s32 k;

    if (D_002211D0 < 0.5f) {
        screen_fade_to_black(8, 0);
    } else {
        screen_fade_to_black(2, 0);
    }
    voice_streams_stop_all(D_002214D0, 0, 0x12C, 0, 0);
    if (*hero_count_ptr >= 2) {
        view_instance_lists_reset();
    }
    D_0023AB10[0] = level_load_state.fB4;
    dma_buffer_reset();
    packet_buffer_set_level_size();
    level_chunk_unregister_classes();
    D_002211F0 = 0;
    D_002211F4 = 0;
    for (i = 0; i < 4; i++) {
        D_002211E0[i] = 0;
        level_fade_in_progress = 0;
    }
    scene_callbacks_reset();
    fog_color_red = level_load_state.red;
    fog_color_green = level_load_state.green;
    fog_color_blue = level_load_state.blue;
    fog_near_distance = level_load_state.fog_near;
    fog_far_distance = level_load_state.fog_far;
    fog_near_intensity = level_load_state.near_fog_amount;
    fog_far_intensity = level_load_state.far_fog_amount;
    view_load_fog_settings(0);
    view_render_params.scale = 0.62f;
    view_setup_projection();
    for (j = 0; j < level_load_state.count; j++) {
        Object *object = level_load_state.objects[j];
        if (object != 0) {
            object->fAC = 0;
            moby_delete(object);
            level_load_state.objects[j] = 0;
        }
    }
    func_004E55C0(0);
    if (is_online_game == 0) {
        Hero *hero;
        f32 ground;

        for (k = 0; hero = hero_list[k], k < 10; k++) {
            if (hero != 0 && hero->moby != 0) {
                hero->methods->set_state(hero, 0, 2, 0, 1);
                ground = collision_ground_height(hero->position, 0, 0, 0.5f, 32.0f);
                if (ground > 2.0f && fabsf(vec_z(hero->position) - ground) < 4.5f) {
                    hero->position = vu0_set_z(hero->position, vu0_float_x(ground));
                }
                hero->f2662 = 0;
                hero_show_weapons(hero);
                if (level_load_state.move != 0) {
                    f32 floor = collision_ground_height(level_load_state.position, 0, 0, 0.5f, 32.0f);
                    if (floor > 2.0f && fabsf(vec_z(level_load_state.position) - floor) < 2.0f) {
                        level_load_state.position = vu0_set_z(level_load_state.position, vu0_float_x(floor));
                    }
                    hero_teleport(hero, &level_load_state.position, &level_load_state.turn, 0, 1, 1, 0, 1);
                }
            }
        }
    }
    if (dialog_state.tree != 0) {
        *(u16 *)(dialog_state.tree + 0x34) &= 0xFFFE;
        if (dialog_state.tree != 0) {
            u8 *first = dialog_state.tree;
            void *second = dialog_state.branch;
            dialog_state.tree = 0;
            dialog_state.branch = 0;
            dialog_show_step(first, second, 1);
        }
    }
    music_set_active_track_value(0x1E);
    if (scripted_scene_end_callback != 0 && D_0023A860[0] == 0 && pending_game_state != 2 && pending_game_state != 1) {
        scripted_scene_end_callback(scripted_scene_end_callback_arg);
        scripted_scene_end_callback = 0;
        scripted_scene_end_callback_arg = 0;
    }
}
