#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Object {
    u8 pad00[0x20];
    s8 state;
    u8 pad21[7];
    struct Object *next;
    u8 pad2C[8];
    u16 flags;
    u8 pad36[0x72];
    void (*update)(struct Object *);
    u8 padAC[0x10];
    s16 classId;
} Object;

extern s32 audio_group_fade_levels[];
extern s32 game_state;
extern s32 scripted_scene_sound_handle;
extern s32 level_speech_stream;
extern void *moby_active_list_tail;
extern Object *moby_active_list;
extern void local_hero_get(s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern s32 sound_update(void);
extern void disc_read_update(f32);
extern s32 voice_stream_get_state(s32, s32, void *);
extern void voice_stream_start(s32, s32);
extern s32 memcard_screen_get_state_level(void);
extern s32 game_state_request(s32, s32, s32, s32, s32);
extern s32 func_L00_00676088(void);
extern void scene_callbacks_reset(void);
extern void func_004FE4A0(void);
extern s32 moby_update_list_build(void *);
extern void func_004FE4D8(void);
extern void moby_update_bounds(Object *);
extern void gui_moby_animate_and_draw(Object *);
extern void menu_preview_update_level_up(s32);
extern void particle_update_all(void);
extern void play_time_tick_with_pad_idle(void);

/* Run one frame of the level's object update: the menu checks, then every live object, then the trailing passes. */
void level_objects_update_frame(s32 pass) {
    Object *object;
    s32 status;

    if (pass == 0) {
        local_hero_get(0);
    }
    gfx_set_fill_color(0, 0, 0);
    audio_group_fade_levels[0] = 0x400;
    audio_group_fade_levels[1] = 0x400;
    sound_update();
    disc_read_update(0.0f);
    if (voice_stream_get_state((s32)&level_speech_stream, scripted_scene_sound_handle, &status) != 0 && status == 4) {
        voice_stream_start((s32)&level_speech_stream, scripted_scene_sound_handle);
    }
    if (memcard_screen_get_state_level() == 3 && game_state == 0) {
        if (game_state_request(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (func_L00_00676088() != 0) {
        return;
    }
    scene_callbacks_reset();
    func_004FE4A0();
    moby_active_list = (Object *)moby_update_list_build(&moby_active_list_tail);
    func_004FE4D8();
    object = moby_active_list;
    while (object != 0) {
        if (object->state >= 0) {
            if (object->classId == 0xDC1) {
                object->update(object);
                if (!(object->flags & 4)) {
                    moby_update_bounds(object);
                }
            } else if (object->classId == 0xCB2 || object->classId == 0xB02 || object->classId == 0x259 ||
                       object->classId == 0xA5C || object->classId == 0x1192) {
                gui_moby_animate_and_draw(object);
                moby_update_bounds(object);
            }
        }
        object = object->next;
    }
    menu_preview_update_level_up(0);
    particle_update_all();
    play_time_tick_with_pad_idle();
}
