#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void vif_scale_texture_to_target(s32, s32, s32, s32, s32, s32, s32, s32);
extern void vif_copy_buffer_256(s32, s32, s32, s32);
extern s32 blur_small_buffer;
extern s32 blur_pong_buffer;
extern s32 blur_ping_buffer;

// Run `vif_scale_texture_to_target` twice with the sizes 0x40 and 0x80 / 0x80 and 0x100 over
// the `blur_small_buffer`, `blur_ping_buffer` and `blur_pong_buffer` values, then `vif_copy_buffer_256`.
void screen_effects_add_upscale_passes(s32 param_a, s32 param_b) {
    vif_scale_texture_to_target(param_a, param_b, blur_small_buffer, 0x40, 0x40, blur_ping_buffer, 0x80, 0x80);
    vif_scale_texture_to_target(param_a, param_b, blur_ping_buffer, 0x80, 0x80, blur_pong_buffer, 0x100, 0x100);
    vif_copy_buffer_256(param_a, param_b, blur_pong_buffer, blur_ping_buffer);
}
