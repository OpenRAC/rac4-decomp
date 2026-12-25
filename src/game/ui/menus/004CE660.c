#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
/* The list fields (+0x2C, +0x50) read through a local s32 *list = screen->fF90 in their own blocks. Also covers frontbin pair func_FB_004CD350. */

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 f18[0xF78];
    s32 fF90[0x1B];
    char fFFC[0x40];
} ChallengeMenu;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    char fD[0x43];
} ChallengeRow;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 f14;
} Info;

extern s32 gui_context_current(void);
extern void func_004CF0A0(void);
extern s32 func_0054AAD8(s32);
extern s32 func_0054AB78(s32);
extern s32 *func_0054A980(s32);
extern s32 level_challenge_count(s32);
extern void func_004FC310(s32, s32, Info *);
extern void func_004A1140(s32 *, void *, s32, void *, s32, s32);
extern void ui_list_set_selected(s32 *, s32);
extern void ui_list_insert_row(s32 *, ChallengeRow *, s32);
extern void func_004A0BF0(s32 *, void *, s32);
extern void func_004A0BE8(s32 *, s32);
extern void *ui_id_offset(s32 *, s32);
extern void gui_group_append_element(s32, s32);
extern s32 gui_element_set_text(void *, char *);
extern void gui_element_set_image_index(void *, s32);
extern void func_00506120(void *, s32);
extern s32 func_00499CA0(void *, s32);
extern void func_0049D170(s32, s32, void *);
extern void func_0049D280(s32, s32);
extern void func_0049C400(s32, s32, s32, void *, s32);
extern void func_0049C290(s32, s32);
extern char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_004CEC50(void);
extern u8 D_0021F93B;
extern u8 D_0021F8E8;
extern s32 challenge_menu_level;
extern s32 current_level;
extern s32 challenge_menu_gui;
extern ChallengeMenu challenge_menu_screens[];
extern ChallengeRow D_00313910[];
extern u8 D_001CDA20[][8];
extern u8 D_001CDB28[];
extern char D_0021FAC0[];
extern char D_0021FAC8[];

/* Entries shown for the current level: none for levels 0xF and 0x23, else 15. */
static inline s32 entry_count(void)
{
    s32 level = func_0054AB78(challenge_menu_level);

    return (level != 0xF && level != 0x23) ? 0xF : 0;
}

/* Sets up the per-player list screen: title widgets, one row per entry, icons and the level name. */
void func_004CE660(void)
{
    s32 player;
    ChallengeMenu *screen;
    s32 i;
    s32 v;
    s32 n;
    s32 *p;
    ChallengeRow *s;
    Info info;

    player = gui_context_current();
    screen = &challenge_menu_screens[player];
    func_004CF0A0();
    if (D_0021F93B == 0 && D_0021F8E8 == 0) {
        challenge_menu_level = func_0054AAD8(current_level);
    }
    screen->f0 = 1;
    screen->f4 = 0;
    func_004A1140(screen->fF90, screen->f18, entry_count(), func_004CEC50, 0x27, 1);
    { s32 *list = screen->fF90; gui_group_append_element(challenge_menu_gui, list[0x2C / 4]); }
    func_004A0BF0(screen->fF90, ui_id_offset(&challenge_menu_gui, 0xB), 1);
    func_004A0BE8(screen->fF90, 1);
    func_0049D170(player, 0, ui_id_offset(&challenge_menu_gui, 0xC));
    func_0049D280(player, 1);
    v = challenge_menu_gui;
    func_0049C400(player, 0, v, ui_id_offset(&challenge_menu_gui, 0xC), 0);
    func_0049C290(player, 1);
    screen->f10 = func_00499CA0(D_001CDA20[func_0054AB78(challenge_menu_level)], -1);
    gui_element_set_image_index(ui_id_offset(&challenge_menu_gui, 0xD), 1);
    func_00506120(ui_id_offset(&challenge_menu_gui, 0xD), screen->f10);
    for (i = 0; i < entry_count(); i++) {
        func_004FC310(func_0054AB78(challenge_menu_level), i, &info);
        s = &D_00313910[i];
        ui_list_insert_row(screen->fF90, s, -1);
        func_004FC310(func_0054AB78(challenge_menu_level), i, &info);
        s->f4 = info.f0;
        s->f8 = info.f4;
        s->fC = info.f14;
        libc_sprintf(s->fD, D_0021FAC0, info.fC, text_get(0x282));
    }
    {
        s32 *list = screen->fF90;
        if (list[0x50 / 4] > 0) {
            ui_list_set_selected(screen->fF90, 0);
        }
    }
    screen->fC = func_00499CA0(D_001CDB28, -1);
    gui_element_set_image_index(ui_id_offset(&challenge_menu_gui, 4), 1);
    func_00506120(ui_id_offset(&challenge_menu_gui, 4), screen->fC);
    screen->f14 = func_00499CA0(D_001CDB28 - 0x70, -1);
    gui_element_set_image_index(ui_id_offset(&challenge_menu_gui, 1), 1);
    func_00506120(ui_id_offset(&challenge_menu_gui, 1), screen->f14);
    n = level_challenge_count(func_0054AB78(challenge_menu_level));
    libc_sprintf(screen->fFFC, D_0021FAC8, n, entry_count());
    gui_element_set_text(ui_id_offset(&challenge_menu_gui, 0x11), screen->fFFC);
    p = func_0054A980(challenge_menu_level);
    gui_element_set_text(ui_id_offset(&challenge_menu_gui, 0x12), 0);
    if (p != 0) {
        gui_element_set_text(ui_id_offset(&challenge_menu_gui, 0x12), text_get(p[2]));
    }
    screen->f8 = 7;
}
