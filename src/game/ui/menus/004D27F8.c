#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_context_current(void);
s32 ui_id_offset(s32 *arg0, s32 arg1);
extern const char *text_get(s32);
extern s32 gui_element_set_text(s32, u32);
extern s32 difficulty_menu_gui;
typedef struct Type1 {
    s32 f0, f4, f8;
    char padC[0x10];
} Type1;
typedef struct Type2 {
    char pad[0x10];
    s32 f10, f14;
} Type2;
extern Type1 difficulty_menu_screens[];
extern Type2 D_003D2A00[];

/* Refresh the current entry's localized label and clear its pending bit. */
void func_004D27F8(void)
{
    Type1 *p = difficulty_menu_screens + gui_context_current();
    if (p->f4 >= 0) {
        s32 handle = ui_id_offset(&difficulty_menu_gui, 5);
        gui_element_set_text(handle, (u32)text_get(D_003D2A00[p->f4].f10));
        p->f8 &= ~1;
    }
}
