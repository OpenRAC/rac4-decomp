#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_screen_start_widgets(void *arg0);
extern void mp_screen_set_selection(void *, s32, s32);
extern void mp_screen_set_hint(void *, u32);
extern void mp_screen_setup_frame(s32 arg0, s32 arg1, s32 arg2);
extern void mp_screen_set_image(void *, s32, s32, s32, s32);
extern void *mp_menu_manager;

/* Opens the start menu: sets its title and footer prompt, saves the context byte at +0x114 and
   sets it to 1, then puts the rows in their starting state. */
void mp_start_menu_open(void *menu) {
    u8 saved;
    s32 selected;
    void *temp_a0;

    mp_screen_setup_frame(menu, 0xB, 0);
    mp_screen_set_image(menu, 0x45, 1, 9, 10);
    saved = *((u8 *)mp_menu_manager + 0x114);
    *((u8 *)mp_menu_manager + 0x114) = 1;
    *((u8 *)menu + 0x260) = saved;
    temp_a0 = *(void **)((u8 *)menu + 0xB0);
    (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 0, 0);
    temp_a0 = *(void **)((u8 *)menu + 0xB4);
    (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 4, 0);
    mp_screen_set_selection(menu, 1, 0);
    temp_a0 = *(void **)((u8 *)menu + 0xB8);
    (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 4, 0);
    temp_a0 = *(void **)((u8 *)menu + 0xBC);
    (*(void (**)(void *, s32, s32))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 4, 0);
    selected = *(s32 *)((u8 *)menu + 0x230);
    if (selected != -1) {
        temp_a0 = *(void **)((u8 *)menu + (selected << 2) + 0xB0);
        mp_screen_set_hint(menu, (*(u32 (**)(void *))((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x44))(temp_a0));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    mp_screen_start_widgets(menu);
}
