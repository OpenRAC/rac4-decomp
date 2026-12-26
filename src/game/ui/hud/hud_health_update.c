#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct HealthHud {
    char _p0[0x40];
    s32 state;
    s32 changed;
    s32 f48;
    f32 fade;
} HealthHud;

extern s32 ui_value_approach_or_snap(f32 *value, f32 target);
extern void hud_health_apply_fade(void);
extern void hud_health_sample(void);
extern void hud_health_animate(void);
extern void hud_health_update_colors(void);
extern void gui_id_base_clear(s32 a0);
extern s32 gui_context_current(void);
extern HealthHud hud_health[];

/* Updates the health HUD for a frame: fades it in or out, reads the values, animates and draws;
   closes the screen once faded out. */
void hud_health_update(s32 screen) {
    HealthHud *hud;

    hud = &hud_health[gui_context_current()];
    switch (hud->state) {
    case 1:
        break;
    case 0:
        if (!(u8)ui_value_approach_or_snap(&hud->fade, 1.0f)) {
            hud->state = 1;
        }
        hud_health_apply_fade();
        break;
    case 2:
        if (!(u8)ui_value_approach_or_snap(&hud->fade, 0.0f)) {
            gui_id_base_clear(screen);
        }
        hud_health_apply_fade();
        break;
    }
    hud_health_sample();
    if (hud->changed != 0) {
        hud_health_animate();
    }
    hud_health_update_colors();
}
