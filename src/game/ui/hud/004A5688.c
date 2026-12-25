#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *, s32);
extern s32 gui_element_set_alpha(s32, f32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 D_00221628;
typedef struct Type1 {
    char pad[0x4C];
    f32 f4C;
} Type1;
extern Type1 hud_health[];

/* Apply the selected channel gain and its derived vertical position. */
void func_004A5688(void)
{
    Type1 *p = hud_health + gui_context_current();
    gui_element_set_alpha(ui_id_offset(&D_00221628, -1), p->f4C);
    gui_element_set_position(ui_id_offset(&D_00221628, -1), 0.5f,
                  (1.0f - p->f4C) * -0.14423077f + 0.5f);
}
