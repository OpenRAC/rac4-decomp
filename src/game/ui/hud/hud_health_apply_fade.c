#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 health_hud_widgets;
typedef struct HealthHud {
    char pad[0x4C];
    f32 fade_alpha;
} HealthHud;
extern HealthHud hud_health[];

/* Apply the selected channel gain and its derived vertical position. */
void hud_health_apply_fade(void)
{
    HealthHud *p = hud_health + gui_context_current();
    gui_element_set_alpha(ui_id_offset(&health_hud_widgets, -1), p->fade_alpha);
    gui_element_set_position(ui_id_offset(&health_hud_widgets, -1), 0.5f,
                  (1.0f - p->fade_alpha) * -0.14423077f + 0.5f);
}
