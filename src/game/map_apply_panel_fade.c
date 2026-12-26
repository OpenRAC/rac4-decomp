#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[12];
    f32 fade;
    char p10[0x160];
} MapPanel;
extern MapPanel map_views[];
extern s32 gui_context_current(void);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);

/* Applies the active record's scalar to two interface properties. */
void map_apply_panel_fade(void)
{
    MapPanel *p = &map_views[gui_context_current()];
    gui_element_set_alpha(0x70000, p->fade);
    gui_element_set_position(0x70000, 0.5f, (1.0f - p->fade) * 0.2f + 0.5f);
}
