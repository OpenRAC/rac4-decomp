#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(VObj *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*set_name)(VObj *, char *);
    u8 pad2C[0x48 - 0x2C];
    void (*set_scale)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    s32 (*set_lines)(VObj *, s32, const char **);
    u8 pad84[0xA0 - 0x84];
    void (*set_always_active)(VObj *, s32);
    u8 padA4[0xE8 - 0xA4];
    void (*set_text)(VObj *, const u8 *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *vtable;
};

/* The part that every menu screen starts with. */
typedef struct {
    u8 pad0[0xB0];
    VObj *unread_icon;
    VObj *unread_label;
    u8 padB8[0xBC - 0xB8];
    VObj *option_list;
    VObj *clan_name_label;
    u8 padC4[0xC8 - 0xC4];
    VObj *buttons[4];
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    u8 padE4[0xF4 - 0xE4];
    VObj *xF4;
    u8 padF8[0x244 - 0xF8];
} Menu;

typedef struct {
    Menu menu;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    u8 x264;
    u8 pad265[0x268 - 0x265];
    s32 x268;
    u8 pad26C[0x274 - 0x26C];
    u8 refresh_pending;
    u8 pad275[0x380 - 0x275];
    s32 x380;
    s32 x384;
    s32 shown_member_id;
    s32 selected_member_id;
    u8 x390;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    u8 *clans;
} Glob;

extern u8 language_setting[];
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;
extern char mp_clan_empty_label[];
extern char mp_clan_screen_pair_format[];
extern Glob *mp_session;

extern void mp_screen_setup_frame(Menu *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern void mp_screen_start_widgets(Menu *);
extern s32 mp_screen_set_selection(Menu *, s32, s32);
extern const char *text_get(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void *mp_unread_message_icon_set(VObj *);
extern void *mp_unread_message_label_set(VObj *);

/* Sets up the member screen: fills the filter list, sizes the title, names the four tabs and picks the first selection. */
void mp_clan_screen_enter(Obj *p) {
    Menu *menu = &p->menu;
    s32 i;

    mp_screen_setup_frame(menu, 0x2D, 0xFFFFFFFF);
    menu->clan_name_label->vtable->set_text(menu->clan_name_label, mp_session->clans + 4);
    {
        const char *labels[2] = {mp_clan_empty_label, text_get(0x1A5A)};
        char buf[80];

        menu->option_list->vtable->set_lines(menu->option_list, 2, labels);
        menu->option_list->vtable->set_state(menu->option_list, 3, 0);
        menu->option_list->vtable->set_always_active(menu->option_list, 1);
        menu->option_list->vtable->x54(menu->option_list, 0);
        menu->xD8->vtable->set_state(menu->xD8, 4, 0);
        menu->xDC->vtable->set_state(menu->xDC, 4, 0);
        menu->xE0->vtable->set_state(menu->xE0, 4, 0);
        if (language_setting[0] == 5) {
            f32 s = 0.8f;

            menu->xF4->vtable->set_scale(menu->xF4, s, s);
        }

        for (i = 0; i < 4; i++) {
            menu->buttons[i]->vtable->set_state(menu->buttons[i], 2, 0);
            menu->buttons[i]->vtable->x54(menu->buttons[i], 0);
        }

        libc_sprintf(buf, mp_clan_screen_pair_format, text_get(0x1334), text_get(0x1335));
        menu->buttons[1]->vtable->set_name(menu->buttons[1], buf);
        libc_sprintf(buf, mp_clan_screen_pair_format, text_get(0x1336), text_get(0x1337));
        menu->buttons[2]->vtable->set_name(menu->buttons[2], buf);
    }
    mp_screen_set_image(menu, 4, 1, 0x28, 0x2A);
    mp_screen_set_image(menu, 5, 2, 3, 0xFFFFFFFF);
    mp_screen_start_widgets(menu);
    mp_screen_set_selection(menu, 0xA, 0);
    {
        u8 one = 1;

        p->x268 = 0;
        p->x260 = 0;
        p->x384 = 0;
        p->shown_member_id = -1;
        p->selected_member_id = -1;
        p->x380 = 0xA;
        p->refresh_pending = one;
        p->x264 = one;
        mp_message_deferred_dispatch_enabled = 1;
        mp_message_prompt_dispatch_enabled = 1;
    }
    mp_unread_message_label_set(menu->unread_label);
    mp_unread_message_icon_set(menu->unread_icon);
    p->x390 = 0;
}
