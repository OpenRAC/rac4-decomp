#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[0x20C - 0x78];
    s32 x20C;
    u8 pad210[0x218 - 0x210];
    s32 x218;
} Arena;

extern Arena scripted_scene;
extern int draw_callbacks;

extern void scripted_scene_moby_pulse_color(s32, s32, s32, s32);
extern void scene_moby_fade_and_glow(s32, s32);
extern void callback_list_append_pal(void *, void (*)(), s32);
extern void moby_joint_glow_draw();

void scripted_scene_update_frame_effects(void) {
    Arena *a;
    s32 obj;
    s32 arg;

    scripted_scene_moby_pulse_color(3, 0x7D, 0, 0);
    scripted_scene_moby_pulse_color(4, 0x7D, 0, 0);
    a = &scripted_scene;
    obj = a->x218;
    arg = a->x20C;
    if (a->x74 >= 0xACB && a->x74 < 0xB15) {
        scene_moby_fade_and_glow(obj, 0);
        callback_list_append_pal(&draw_callbacks, moby_joint_glow_draw, arg);
    }
    if (a->x74 >= 0xB12 && a->x74 < 0xB61) {
        callback_list_append_pal(&draw_callbacks, moby_joint_glow_draw, arg);
        scene_moby_fade_and_glow(obj, 1);
    }
    if (a->x74 >= 0xB61 && a->x74 < 0xBA0) {
        scene_moby_fade_and_glow(obj, 2);
        callback_list_append_pal(&draw_callbacks, moby_joint_glow_draw, arg);
    }
    if (a->x74 >= 0xBA0 && a->x74 < 0xBD8) {
        scene_moby_fade_and_glow(obj, 3);
        callback_list_append_pal(&draw_callbacks, moby_joint_glow_draw, arg);
    }
    if (a->x74 >= 0xBFC && a->x74 < 0xC16) {
        scene_moby_fade_and_glow(obj, 5);
        callback_list_append_pal(&draw_callbacks, moby_joint_glow_draw, arg);
    }
    if (a->x74 >= 0xC16 && a->x74 < 0xC2C) {
        scene_moby_fade_and_glow(obj, 6);
        callback_list_append_pal(&draw_callbacks, moby_joint_glow_draw, arg);
    }
}
