#include "common.h"
#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

f32 effect_glow_first_layer_rotation = 0.0f;
f32 effect_glow_second_layer_rotation = 1.5707964f;
f32 effect_glow_third_layer_rotation = 3.1415927f;
f32 effect_glow_inner_sprite_rotation = 0.0f;
f32 effect_glow_outer_sprite_rotation = 0.0f;
f32 effect_glow_middle_sprite_rotation = 0.0f;

extern s32 D_00221388;

extern f32 rand_range(f32 low, f32 high);
extern f32 angle_add_pal(f32 angle, f32 step);
extern void draw_billboard(const f32 *position, s32 texture, u32 color, s32 style,
                          f32 size, f32 depth, f32 rotation);
extern void draw_two_layer_billboard(void *, const f32 *, s32, s32, u32,
                          f32, f32, f32, f32, f32, f32, s32);

// Steps six angles through `angle_add_pal` by `rand_range`(low, high) degrees, then makes eight
// `draw_billboard` calls (0x49, 0x4A) and three `draw_two_layer_billboard` calls at the object position, sized from data word 22.
void effect_glow_layers_draw(u8 *object) {
    const f32 *state = (const f32 *)((PalObject *)object)->data;
    const f32 *position = (const f32 *)(object + 0x10);

    effect_glow_first_layer_rotation = angle_add_pal(effect_glow_first_layer_rotation, rand_range(-1.0f, -2.0f) * 0.017453292f);
    effect_glow_inner_sprite_rotation = angle_add_pal(effect_glow_inner_sprite_rotation, rand_range(-2.0f, -4.0f) * 0.017453292f);
    effect_glow_second_layer_rotation = angle_add_pal(effect_glow_second_layer_rotation, rand_range(-1.0f, -3.0f) * 0.017453292f);
    effect_glow_outer_sprite_rotation = angle_add_pal(effect_glow_outer_sprite_rotation, rand_range(-3.0f, -5.0f) * 0.017453292f);
    effect_glow_third_layer_rotation = angle_add_pal(effect_glow_third_layer_rotation, rand_range(-1.0f, -3.0f) * 0.017453292f);
    effect_glow_middle_sprite_rotation = angle_add_pal(effect_glow_middle_sprite_rotation, rand_range(-1.0f, -4.0f) * 0.017453292f);

    draw_billboard(position, 0x49, 0x7F400505, 0, state[22] * 1.2f * 2.0f, 0.01f, effect_glow_outer_sprite_rotation);
    draw_billboard(position, 0x49, 0x7F200505, 0, state[22] * 1.1f * 2.0f, 0.01f, -effect_glow_middle_sprite_rotation);
    draw_billboard(position, 0x49, 0x7F400505, 0, state[22] * 0.9f * 2.0f, 0.01f, effect_glow_inner_sprite_rotation);
    draw_billboard(position, 0x49, 0x7F200505, 0, state[22] * 2.0f, 0.01f, -effect_glow_inner_sprite_rotation);
    draw_billboard(position, 0x4A, 0x7F400505, 0, state[22] * 1.2f * 2.0f, 0.01f, -effect_glow_outer_sprite_rotation);
    draw_billboard(position, 0x4A, 0x7F200505, 0, state[22] * 1.1f * 2.0f, 0.01f, effect_glow_middle_sprite_rotation);
    draw_billboard(position, 0x4A, 0x7F400505, 0, state[22] * 0.9f * 2.0f, 0.01f, -effect_glow_inner_sprite_rotation);
    draw_billboard(position, 0x4A, 0x7F200505, 0, state[22] * 2.0f, 0.01f, effect_glow_inner_sprite_rotation);

    draw_two_layer_billboard(&D_00221388, position, 0x47, 0x48, 0x35FF0032, state[22] * 1.4f * 2.0f,
                  1.0f, 1.0f, effect_glow_first_layer_rotation, -effect_glow_inner_sprite_rotation, 0.0f, 0);
    draw_two_layer_billboard(&D_00221388, position, 0x47, 0x48, 0x35804020, state[22] * 1.4f * 2.0f,
                  1.0f, 1.0f, -effect_glow_second_layer_rotation, effect_glow_outer_sprite_rotation, 0.05f, 0);
    draw_two_layer_billboard(&D_00221388, position, 0x47, 0x48, 0x357F2020, state[22] * 1.4f * 2.0f,
                  1.0f, 1.0f, effect_glow_third_layer_rotation, -effect_glow_middle_sprite_rotation, 0.1f, 0);
}
