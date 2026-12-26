#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x24];
    u8 visible;
    u8 pad25[3];
    f32 fade;
    u8 pad2C[4];
} UiPlate;

typedef struct {
    UiPlate e[10];
    u8 pad[0x20];
} UiPlateContext;

extern UiPlate ui_full_screen_plates[];
extern UiPlateContext ui_player_plates[];

extern f32 math_approach_fraction_pal(f32 *value, f32 target, f32 fraction, f32 minimum);
extern s32 ui_value_decay_step(s32 arg0);
extern s32 gui_context_current_pal(void);
void ui_plate_redraw(s32 player, s32 index);

// Ease each slot's level toward its target and refresh the slots that changed.

/* Eases the fade of the current context's plate widget and redraws it when it changed. */
void ui_plates_update(void) {
    s32 context;
    s32 i;
    UiPlate *plate;
    UiPlate *row;
    UiPlate *alt;
    s32 r;
    s32 changed;

    context = gui_context_current_pal();
    alt = ui_full_screen_plates;
    row = ui_player_plates[context].e;
    for (i = 0; i < 1; i++) {
        if (context == 4) {
            plate = (UiPlate *)((u32)i * sizeof(*alt) + (u32)alt);
        } else {
            plate = &row[i];
        }
        if (plate->fade == 0.0f && plate->visible == 0) {
            continue;
        }
        r = ui_value_decay_step((s32)plate);
        changed = math_approach_fraction_pal(&plate->fade, (f32)plate->visible, 0.0f, 0.04f) != 0.0f;
        if (changed | r) {
            ui_plate_redraw(context, i);
        }
    }
}
