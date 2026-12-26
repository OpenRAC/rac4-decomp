#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void scripted_scene_moby_pulse_color(s32, s32, s32, s32);
extern void func_L00_005B0038(void *, void (*)(void), void *);
extern void scene_moby_fade_and_glow(s32, s32);
extern void moby_joint_glow_draw(void);
extern s32 draw_callbacks;
extern u8 scripted_scene[];

/* Per-frame effects of a scripted scene: colors two of its mobys and, inside six frame ranges,
   registers a draw callback and switches the state of one of them (`scene_moby_fade_and_glow` with 0 to
   6). */
void scripted_scene_update_frame_effects(void) {
    u8 *scene;
    s32 moby_a;
    s32 moby_b;

    scripted_scene_moby_pulse_color(3, 0x96, 0, 0);
    scripted_scene_moby_pulse_color(4, 0x96, 0, 0);
    scene = scripted_scene;
    moby_a = *(s32 *)(scene + 0x218);
    moby_b = *(s32 *)(scene + 0x20C);
    if ((u32)(*(s32 *)(scene + 0x74) - 0xCF4) < 0x58U) {
        scene_moby_fade_and_glow(moby_a, 0);
        func_L00_005B0038(&draw_callbacks, moby_joint_glow_draw, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xD49) < 0x5FU) {
        func_L00_005B0038(&draw_callbacks, moby_joint_glow_draw, moby_b);
        scene_moby_fade_and_glow(moby_a, 1);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xDA8) < 0x4BU) {
        scene_moby_fade_and_glow(moby_a, 2);
        func_L00_005B0038(&draw_callbacks, moby_joint_glow_draw, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xDF3) < 0x44U) {
        scene_moby_fade_and_glow(moby_a, 3);
        func_L00_005B0038(&draw_callbacks, moby_joint_glow_draw, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xE62) < 0x1FU) {
        scene_moby_fade_and_glow(moby_a, 5);
        func_L00_005B0038(&draw_callbacks, moby_joint_glow_draw, moby_b);
    }
    if ((u32)(*(s32 *)(scene + 0x74) - 0xE81) < 0x1AU) {
        scene_moby_fade_and_glow(moby_a, 6);
        func_L00_005B0038(&draw_callbacks, moby_joint_glow_draw, moby_b);
    }
}
