/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyClass *data;
    u8 pad28[0x70 - 0x28];
    f32 size;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 frame;
    u8 pad78[0x1F0 - 0x78];
    Moby *right;
    Moby *left;
} Scene;

s32 scripted_scene_lamps_last_frame = 0xffffffff;
extern vu0_q D_L00_0021E310;
struct {
    vu0_q *value;
} scripted_scene_lamp_offset = { &D_L00_0021E310 };
extern Scene D_L00_0023BF00;
extern f32 math_sin(f32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 rand_below_pal(s32);
extern void moby_set_rgb_packed(void *, s32);
extern void transition_sound_play(s32);
extern void level_sound_slot_stop(s32);
extern s32 level_sound_slot_is_playing(s32);

/* Lights the two lamps of a scene by its frame: they flicker, then pulse with a sound, then stay on. */
void scripted_scene_update_lamps(void)
{
    Moby *left, *right;
    s32 color;

    if (D_L00_0023BF00.frame == scripted_scene_lamps_last_frame) {
        return;
    }
    scripted_scene_lamps_last_frame = D_L00_0023BF00.frame;
    left = D_L00_0023BF00.left;
    right = D_L00_0023BF00.right;
    if (D_L00_0023BF00.frame >= 0x87 && D_L00_0023BF00.frame < 0xA7) {
        if (D_L00_0023BF00.frame == 0xA2) {
            transition_sound_play(2);
        }
        color = rand_below_pal(5) != 0 ? 0x80808080 : 0x20202020;
        moby_set_rgb_packed(left, color);
        moby_set_rgb_packed(right, color);
    } else if (D_L00_0023BF00.frame >= 0xA7 && D_L00_0023BF00.frame < 0x13D) {
        if (level_sound_slot_is_playing(5) == 0) {
            transition_sound_play(5);
        }
        color = color_mix_pal(0x502020FF, 0x50202020,
                              (math_sin((f32)(D_L00_0023BF00.frame % 25) / 25.0f * 2.0f * 3.1415927f - 3.1415927f) + 1.0f) * 0.5f);
        moby_set_rgb_packed(left, color);
        moby_set_rgb_packed(right, color);
    } else if (D_L00_0023BF00.frame >= 0x13D) {
        if (level_sound_slot_is_playing(5) != 0) {
            level_sound_slot_stop(5);
        }
        moby_set_rgb_packed(left, 0x50406040);
        moby_set_rgb_packed(right, 0x50406040);
    }
    left->size = left->data->scale * 5.0f;
    left->position = vu0_add_xyz(left->position, *scripted_scene_lamp_offset.value);
}
