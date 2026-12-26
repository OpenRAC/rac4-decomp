#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    u8 unknown[8];
    s16 item;
    s16 slot;
} D_00327A60_t;
extern D_00327A60_t menu_preview[];
typedef struct {
    u8 unknown0[0xD];
    u8 allowed[10];
    u8 unknown17[5];
    u16 texture;
    u8 unknown1E[0x1A];
} ModeDefinition;
extern const ModeDefinition *alpha_mod_def_get(s32);

typedef struct {
    f32 vertices[8];
    ModeDefinition definition;
} MenuIcon;

extern s32 D_00221270;

extern void quad_corners_from_rect(f32 *, f32, f32, f32, f32);
extern void draw_screen_quad_solid(const f32 *, u32, u64);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern s32 hud_group_find_element(s32, s32);
extern s64 hud_texture_get_tex0(s32);
extern s32 weapon_get_level_mod(s32 item, s32 slot);

/* Draws the icon of the previewed item's next level in a fixed rectangle. */
void menu_preview_draw_upgrade_icon(void)
{
    MenuIcon icon;
    s64 texture;

    icon.definition = *alpha_mod_def_get(weapon_get_level_mod(menu_preview[0].item, menu_preview[0].slot + 1));
    quad_corners_from_rect(icon.vertices, 390.0f, 345.0f, 430.0f, 385.0f);
    texture = hud_texture_get_tex0(hud_group_find_element(icon.definition.texture, 0));
    gs_set_blend_mode(&D_00221270, 2, 1, 1);
    draw_screen_quad_solid(icon.vertices, 0xAAAAAAAA, texture);
}
