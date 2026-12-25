#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 f0;
    u8 pad[0x70];
} Type1;

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern s32 gui_element_set_text(u32, const char *);
extern s32 gui_context_current(void);

extern s8 D_0021F9C0[];
extern s8 D_0021F9D0[];
extern s32 D_00221880;
extern s8 D_0030B6F8[];
extern Type1 weapon_mod_menus[];

/* Rebuilds the button prompt string, with an extra entry in phase 2 (alpha mods), and shows it. */
void func_004C2DE8(void) {
    Type1 *menu;

    menu = &weapon_mod_menus[gui_context_current()];
    gui_element_set_text(ui_id_offset(&D_00221880, 0x41), D_0030B6F8);
    if (menu->f0 == 2) {
        s8 *format = D_0021F9C0;
        s32 a = text_get(0x30D1);
        s32 b = text_get(0x30D2);
        libc_sprintf(D_0030B6F8, format, a, b, text_get(0x2350));
    } else {
        s8 *format = D_0021F9D0;
        s32 a = text_get(0x234F);
        libc_sprintf(D_0030B6F8, format, a, text_get(0x2350));
    }
}
