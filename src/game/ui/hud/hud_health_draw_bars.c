/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct HealthHud {
    f32 power;
    f32 power_shown;
    f32 power_limit;
    f32 health;
    f32 health_shown;
    f32 health_limit;
    u8 pad18[8];
    f32 f20;
    u8 pad24[4];
    u8 riding;
    u8 pad29[3];
    f32 slide;
    char text[8];
    s32 health_flash;
    s32 power_flash;
    u8 pad40[0x10];
} HealthHud;

typedef struct Vehicle {
    u8 pad0[0x324];
    s32 *kind;
} Vehicle;

typedef struct Player {
    u8 pad0[0x2EF4];
    Vehicle *vehicle;
} Player;

extern HealthHud hud_health[];
extern s32 is_online_game;
extern char hud_health_text_format[];
extern s32 health_hud_widgets;
extern s32 hud_health_gui;
extern s32 hud_health_vehicle_bar_images[];

extern s32 libc_sprintf(char *, const char *, ...);
extern s32 color_mix(s32, s32, f32);
extern f32 math_unlerp_clamped(f32, f32, f32);
extern void gui_element_set_fill_fraction(s32, s32, f32, f32, s32);
extern s32 ui_palette_get_color(s32, s32);
extern s32 ui_player_get_color(s32, s32);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_color(s32, u32);
extern s32 gui_element_set_image_index(u32, s32);
extern s32 gui_context_current(void);
extern Player *local_hero_get(s32);

/* Draws the health and power bars of the player: slides the two panels, writes the health and sets both ends of the bar that is shown. */
void hud_health_draw_bars(void) {
    s32 index = gui_context_current();
    HealthHud *state = &hud_health[index];
    Player *player = local_hero_get(index);
    s32 color;
    s32 part;
    f32 now;
    f32 shown;

    part = health_hud_widgets;
    gui_element_set_position(part, 0.5f, math_unlerp_clamped(state->slide, 0.0f, 0.6f) * -0.14423077f + 0.5f);
    part = hud_health_gui;
    gui_element_set_position(part, 0.5f, (1.0f - math_unlerp_clamped(state->slide, 0.4f, 1.0f)) * -0.14423077f + 0.5f);
    if (state->riding) {
        gui_element_set_image_index(ui_id_offset(&hud_health_gui, 9), hud_health_vehicle_bar_images[*player->vehicle->kind]);
    }
    if (is_online_game != 1) {
        part = ui_id_offset(&health_hud_widgets, 9);
        gui_element_set_fill_fraction(part, ui_id_offset(&health_hud_widgets, 0xA), state->f20, 0.0f, 0);
        libc_sprintf(state->text, hud_health_text_format, state->health_limit >= 100.0f ? 3 : 2, (s32)state->health, (s32)state->health_limit);
    }
    if (state->riding) {
        now = state->power / state->power_limit;
        shown = state->power_shown / state->power_limit;
        color = ui_palette_get_color(4, 1);
        color = color_mix(color, 0x80FFFFFF, math_unlerp_clamped((f32)state->power_flash, 15.0f, 30.0f));
        gui_element_set_color(ui_id_offset(&hud_health_gui, 7), color);
        gui_element_set_fill_fraction(ui_id_offset(&hud_health_gui, 6), ui_id_offset(&hud_health_gui, 8), shown < now ? shown : now, 0.0f, 0);
        part = ui_id_offset(&hud_health_gui, 6);
        gui_element_set_fill_fraction(part, ui_id_offset(&hud_health_gui, 7), shown > now ? shown : now, 0.0f, 0);
    } else {
        now = state->health / state->health_limit;
        shown = state->health_shown / state->health_limit;
        color = ui_player_get_color(index, 1);
        color = color_mix(color, 0x80FFFFFF, math_unlerp_clamped((f32)state->health_flash, 15.0f, 30.0f));
        gui_element_set_color(ui_id_offset(&health_hud_widgets, 7), color);
        gui_element_set_fill_fraction(ui_id_offset(&health_hud_widgets, 6), ui_id_offset(&health_hud_widgets, 8), shown < now ? shown : now, 0.0f, 0);
        part = ui_id_offset(&health_hud_widgets, 6);
        gui_element_set_fill_fraction(part, ui_id_offset(&health_hud_widgets, 7), shown > now ? shown : now, 0.0f, 0);
    }
}
