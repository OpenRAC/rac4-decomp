/* cflags: @divpad */
#include "common.h"

#include "vu0.h"
#include "pal/global_002215D0.h"
#include "pal/category_record.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position, rotation;
} Player;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x13];
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
} Object;

typedef struct {
    vu0_q position, rotation;
    u8 pad20[0x20];
    vu0_q origin, matrix[3], direction;
} Snapshot;

typedef struct {
    s16 frame, duration;
    f32 step;
    s16 item, slot;
    u8 fC, fD;
    s16 fE;
    vu0_q position, rotation;
    u8 f30, active, f32, f33;
    s16 f34, f36;
    s32 f38, f3C;
    u8 f40, pad41[0xF];
    vu0_q origin, matrix[3], direction;
    u8 fA0, padA1[7];
    Object *objects[4];
    s32 args[4], saved_fade_level_0, saved_fade_level_1;
    f32 saved_scene_fade;
} MenuPreview;

typedef struct { vu0_q rows[3]; } Matrix;
typedef struct { vu0_q position, rotation; } Transform;

typedef struct {
    vu0_q origin, direction, matrix[3];
} Camera;

extern MenuPreview menu_preview;
extern Camera camera_position;
extern s32 audio_group_fade_levels[];
extern f32 D_002212D0[2];
extern u32 mission_voice_stream;
s32 level_up_voice_loading = 0;
s32 level_up_voice_wait_frames = 0;
s32 level_up_camera_move_frames = 20;
extern void *local_hero_get(s32);
extern void snd_queue_command_16_ntsc(s32);
extern void func_00489F10(s32);
extern s32 snd_dispatch_callbacks(void);
extern s32 voice_stream_get_state(s32, s32, s32 *);
extern u32 voice_stream_request(s32, s32, s32, u32, s32);
extern Object *menu_preview_setup_moby(s32, s32, s32);
extern void weapon_set_upgraded_appearance(Object *, s32, s32);

/* Save the camera and prepare the selected menu object previews. */
void menu_preview_start(Player *player)
{
    s32 live;
    s32 id, item, level, i, j;
    s32 status;
    Snapshot *saved;

    if (!player)
        player = local_hero_get(0);
    saved = (Snapshot *)&menu_preview.position;
    *(Transform *)saved = *(Transform *)&player->position;
    saved->origin = camera_position.origin;
    *(Matrix *)menu_preview.matrix = *(Matrix *)camera_position.matrix;
    saved->direction = camera_position.direction;
    menu_preview.saved_fade_level_0 = audio_group_fade_levels[0];
    menu_preview.saved_fade_level_1 = audio_group_fade_levels[1];
    menu_preview.saved_scene_fade = D_002212D0[0];
    menu_preview.fA0 = 0;
    live = 0;
    snd_queue_command_16_ntsc(0xCD);
    func_00489F10(0);
    snd_dispatch_callbacks();
    if (voice_stream_get_state((s32)&D_002215D0__pal, mission_voice_stream, &status))
        live = status != 0;
    if (!live) {
        mission_voice_stream = voice_stream_request((s32)&D_002215D0__pal, 0x50, 4, 0, 0);
        level_up_voice_loading = 1;
        level_up_voice_wait_frames = 0;
    }
    menu_preview.duration = (level_up_camera_move_frames * 5 + 2) / 6;
    menu_preview.step = 1.0f / level_up_camera_move_frames;
    menu_preview.f34 = 110;
    menu_preview.f32 = 1;
    menu_preview.fE = 1;
    menu_preview.f40 = 0;
    menu_preview.frame = 0;
    menu_preview.fC = 0;
    menu_preview.fD = 0;
    menu_preview.f38 = 0;
    menu_preview.f3C = 0;
    menu_preview.f36 = 0;
    item = menu_preview.item;
    id = *(s16 *)((u8 *)weapon_def_get(item, 0) + 0x20);
    level = menu_preview.slot + 1;
    for (j = 3; j >= 0; j--)
        menu_preview.objects[j] = 0;
    menu_preview.objects[0] = menu_preview_setup_moby(id, -1, menu_preview.args[0]);
    if (item == 2)
        menu_preview.objects[1] = menu_preview_setup_moby(id, -1, menu_preview.args[1]);
    menu_preview.objects[2] = menu_preview_setup_moby(id, -1, menu_preview.args[2]);
    menu_preview.objects[3] = menu_preview_setup_moby(0x2715, -1, menu_preview.args[3]);
    menu_preview.objects[3]->scale = 0.01f;
    for (i = 0; i < 4; i++) {
        Object *obj = menu_preview.objects[i];
        if (obj && obj->state != 0xFE && obj->state != 0xFD) {
            obj->flags |= 0x41;
            weapon_set_upgraded_appearance(menu_preview.objects[i], item, level);
        }
    }
    menu_preview.active = 1;
}
