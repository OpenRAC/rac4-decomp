#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 unknown0[0x40];
    s32 phase;
    s32 changed;
    u8 unknown48[4];
    f32 fade;
} State;
extern State hud_health[];
extern s32 gui_context_current_pal(void);
extern s32 func_0049B418(f32 *, f32);
extern void gui_id_base_clear(void *);
extern void hud_health_apply_fade(void);
extern void hud_health_sample(void);
extern void hud_health_animate(void);
extern void hud_health_update_colors(void);

/* Updates the health HUD for a frame: fades it in or out, reads the values, animates and draws;
   closes the screen once faded out. */
void hud_health_update(void *object)
{
    State *state = (State *)((u32)hud_health + (u32)gui_context_current_pal() * 0x50);

    switch (state->phase) {
    case 0:
        if (!(u8)func_0049B418(&state->fade, 1.0f)) {
            state->phase = 1;
        }
        hud_health_apply_fade();
        break;
    case 1:
        break;
    case 2:
        if (!(u8)func_0049B418(&state->fade, 0.0f)) {
            gui_id_base_clear(object);
        }
        hud_health_apply_fade();
        break;
    }
    hud_health_sample();
    if (state->changed) {
        hud_health_animate();
    }
    hud_health_update_colors();
}
