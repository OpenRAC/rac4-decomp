#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 phase;
    u8 tail[0x70];
} State;
extern State weapon_mod_menus[];
extern char weapon_mod_menu_prompt_text[];
extern s32 D_00221980;
extern const char weapon_mod_menu_three_prompt_format[];
extern const char weapon_mod_menu_two_prompt_format[];
extern s32 gui_context_current_pal(void);
extern s32 ui_id_offset_pal(s32 *, s32);
extern s32 gui_element_set_text(s32, const char *);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);

/* Rebuilds the button prompt string, with an extra entry in phase 2 (alpha mods), and shows it. */
void weapon_mod_menu_refresh_prompt(void)
{
    State *state = (State *)((u32)weapon_mod_menus + (u32)gui_context_current_pal() * 0x74);

    gui_element_set_text(ui_id_offset_pal(&D_00221980, 0x41), weapon_mod_menu_prompt_text);
    if (state->phase == 2) {
        const char *format = weapon_mod_menu_three_prompt_format;
        const char *second;
        const char *first = text_get(0x30D1);
        second = text_get(0x30D2);
        libc_sprintf(weapon_mod_menu_prompt_text, format, first, second, text_get(0x2350));
    } else {
        const char *format = weapon_mod_menu_two_prompt_format;
        const char *first = text_get(0x234F);
        libc_sprintf(weapon_mod_menu_prompt_text, format, first, text_get(0x2350));
    }
}
