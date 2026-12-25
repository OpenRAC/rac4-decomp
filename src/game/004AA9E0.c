#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[12];
    f32 fC;
    char p10[0x160];
} Type1;
extern Type1 map_views[];
extern s32 gui_context_current(void);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);

/* Applies the active record's scalar to two interface properties. */
void func_004AA9E0(void)
{
    Type1 *p = &map_views[gui_context_current()];
    gui_element_set_alpha(0x70000, p->fC);
    gui_element_set_position(0x70000, 0.5f, (1.0f - p->fC) * 0.2f + 0.5f);
}
