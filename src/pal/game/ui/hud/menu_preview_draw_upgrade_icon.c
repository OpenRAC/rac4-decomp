#include "common.h"
#include "pal/menu_selection_00327A60.h"
#include "pal/mode_definition_0054B050.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    f32 vertices[8];
    PalModeDefinition definition;
} MenuIcon;

extern s32 D_00221370;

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
    gs_set_blend_mode(&D_00221370, 2, 1, 1);
    draw_screen_quad_solid(icon.vertices, 0xAAAAAAAA, texture);
}
