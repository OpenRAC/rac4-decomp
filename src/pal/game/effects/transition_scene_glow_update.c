#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

extern f32 transition_scene_glow_phase;
extern s32 scene_glow_color_short;
extern s32 D_00222010__pal;
extern f32 scene_glow_size;
extern f32 scene_glow_camera_offset;
extern s32 D_00221318;

extern void moby_pulse_color(u8 *obj, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void moby_joint_world_position_pal(u8 *obj, s32 flag, void *out);
extern f32 angle_add_pal(f32, f32);
extern f32 math_sin(f32);
extern void callback_list_append_pal(void *, void (*)(void *), void *);
extern void scene_glow_draw_square(void *);

/* Prepares the glow of a scene object: takes a point from the object, pulses a color's alpha and
   queues a callback to draw it. */
void transition_scene_glow_update(u8 *moby)
{
    u128 glow_position;
    f32 wave;

    *(u16 *)(moby + 0x34) |= 0x10;
    moby_pulse_color(moby, 0x38, 0x88, 0x40, 0x80, 0x18, 0x40, 0x18, 0x64);
    moby_joint_world_position_pal(moby, *(s16 *)(moby + 0xBC) == 10, &glow_position);
    transition_scene_glow_phase = angle_add_pal(transition_scene_glow_phase, 0.080285154f);
    wave = math_sin(transition_scene_glow_phase);
    *(u128 *)&D_00222010__pal = glow_position;
    scene_glow_size = 0.04f;
    scene_glow_camera_offset = 0.07f;
    scene_glow_color_short = (((s32)((wave * 0.5f + 0.5f) * 13.0f) + 0x17) << 24) | 0xC0;
    callback_list_append_pal(&D_00221318, scene_glow_draw_square, moby);
}
