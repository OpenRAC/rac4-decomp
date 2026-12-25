#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct State {
    s32 phase, unknown04;
    u32 flags;
    s32 choice, mode;
} State;
extern u8 weapon_mod_menus[];
extern s32 func_00506BB8(void);
extern void func_00502520(void *descriptor);
extern void weapon_mod_menu_update_weapon_list(void);
extern void func_004C5310(void);
extern void func_004C54C0(void);
extern void func_0049CF80(s32 context, s32 channel);
extern void func_0049D0C8(s32 context, s32 channel);
extern void func_0049D060(s32 context, s32 channel, s32 enabled);
extern void func_004C2FC8(void);
extern void func_004C3010(void);
extern void func_004C37C8(void);
extern void func_004C3A08(void);
extern void func_004C3578(void);
extern void weapon_mod_menu_refresh_weapon_icon(void);
extern void weapon_mod_menu_scroll_tabs(void);
extern void func_004C3C10(void);

/* Per-frame update of the weapon mod screen: runs the handler for the current phase (weapon
   list, alpha mods, omega mods or closing) and then every refresh requested by the flag bits. */
void func_004C2DD0(void *descriptor)
{
    s32 context = func_00506BB8();
    State *state = (State *)((u32)weapon_mod_menus + (u32)context * 0x74u);

    switch (state->phase) {
    case 0:
        state->phase = 1;
        break;
    case 1:
        weapon_mod_menu_update_weapon_list();
        break;
    case 2:
        func_004C5310();
        break;
    case 3:
        func_004C54C0();
        break;
    case 4:
        func_00502520(descriptor);
        break;
    }
    if (state->phase == 1) {
        if (state->mode == 0) {
            func_0049CF80(context, 2);
            func_0049D0C8(context, 1);
            func_0049D060(context, 0, 1);
        } else {
            func_0049CF80(context, 2);
            func_0049D0C8(context, 0);
            func_0049D060(context, 1, 1);
        }
    } else {
        func_0049D0C8(context, 0);
        func_0049D0C8(context, 1);
    }
    if (state->flags & 1)
        func_004C2FC8();
    if (state->flags & 2)
        func_004C3010();
    if (state->flags & 0x10)
        func_004C37C8();
    if (state->flags & 0x40)
        func_004C3A08();
    if (state->flags & 0x20)
        func_004C3578();
    if (state->flags & 4)
        weapon_mod_menu_refresh_weapon_icon();
    if (state->flags & 8)
        weapon_mod_menu_scroll_tabs();
    if (state->flags & 0x80)
        func_004C3C10();
}
