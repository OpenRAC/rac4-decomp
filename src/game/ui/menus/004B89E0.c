#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 phase;
    s32 selected;
    s32 first;
    s32 second;
} D_0030A160_t;
typedef void (*ResidentOptionAction)(s32 direction);
typedef struct {
    u8 enabled;
    u8 pad01[3];
    s32 first;
    s32 second;
    s32 third;
    ResidentOptionAction action;
} D_003D9370_t;
extern D_003D9370_t D_003D9370[];
extern D_0030A160_t D_0030A160[];

extern s32 options_menu_page;
extern s32 gui_context_current(void);
extern s32 ui_id_offset(s32 *, s32);
extern void func_0049C158(s32, s32, s32, s32);
extern s32 gui_element_set_color(s32, u32);

/* Draw the active choice and apply the selected tint to its two labels. */
void func_004B89E0(void)
{
    s32 context = gui_context_current();
    s32 selected;

    selected = D_0030A160[context].selected;
    func_0049C158(context, 0, ui_id_offset(&options_menu_page, D_003D9370[selected].first), 0);
    gui_element_set_color(ui_id_offset(&options_menu_page, D_003D9370[selected].second), 0x80D0D0D0);
    gui_element_set_color(ui_id_offset(&options_menu_page, D_003D9370[selected].third), 0x80D0D0D0);
}
