#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Pair {
    char *a;
    s32 b;
} Pair;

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
    s32 (*set_lines)(VObj *, s32, Pair *);
    u8 pad84[0xA0 - 0x84];
    void (*set_always_active)(VObj *, s32);
    u8 padA4[0xE8 - 0xA4];
    void (*set_text)(VObj *, const u8 *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *vtable;
};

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
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    u8 padF0[0x100 - 0xF0];
    VObj *x100;
    u8 pad104[0x240 - 0x104];
    s32 widget_id_base;
    u8 pad244[0x260 - 0x244];
    u8 x260;
    u8 pad261[0x36C - 0x261];
    s32 x36C;
    s32 x370;
    u8 pad374[0x474 - 0x374];
    s32 shown_member_id;
    s32 selected_member_id;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    u8 *clans;
} Glob;

extern u8 language_setting[];
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;
extern char mp_clan_leader_empty_label[];
extern char mp_clan_leader_pair_format[];
extern Glob *mp_session;

extern void mp_screen_setup_frame(Obj *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern void mp_screen_start_widgets(Obj *);
extern void mp_screen_set_selection(Obj *, s32, s32);
extern s32 func_L00_005C9F50(s32);
extern s32 libc_sprintf(char *, const char *, ...);
extern void mp_unread_message_icon_set(VObj *);
extern void mp_unread_message_label_set(VObj *);

/* Sets up the leader screen: shows the clan name, fills the option and button widgets, registers
   the header widgets and resets the selection state. */
void mp_clan_leader_screen_enter(Obj *screen) {
    Pair arg;
    Pair text;
    char buf[80];
    s32 i;

    mp_screen_setup_frame(screen, 0x39, 0xFFFFFFFF);
    screen->clan_name_label->vtable->set_text(screen->clan_name_label, mp_session->clans + 4);
    text.a = mp_clan_leader_empty_label;
    text.b = func_L00_005C9F50(0x1A5A);
    arg = text;
    screen->option_list->vtable->set_lines(screen->option_list, 2, &arg);
    screen->option_list->vtable->set_state(screen->option_list, 3, 0);
    screen->option_list->vtable->set_always_active(screen->option_list, 1);
    screen->option_list->vtable->x54(screen->option_list, 0);
    screen->xD8->vtable->set_state(screen->xD8, 4, 0);
    screen->xDC->vtable->set_state(screen->xDC, 3, 0);
    screen->xE0->vtable->set_state(screen->xE0, 4, 0);
    screen->xE4->vtable->set_state(screen->xE4, 4, 0);
    screen->xE8->vtable->set_state(screen->xE8, 2, 0);
    screen->xEC->vtable->set_state(screen->xEC, 2, 0);
    if (language_setting[0] == 5) {
        f32 s = 0.8f;
        screen->x100->vtable->set_scale(screen->x100, s, s);
    }
    for (i = 0; i < 4; i++) {
        screen->buttons[i]->vtable->set_state(screen->buttons[i], 2, 0);
        screen->buttons[i]->vtable->x54(screen->buttons[i], 0);
    }
    libc_sprintf(buf, mp_clan_leader_pair_format, func_L00_005C9F50(0x1334), func_L00_005C9F50(0x1335));
    screen->buttons[1]->vtable->set_name(screen->buttons[1], buf);
    libc_sprintf(buf, mp_clan_leader_pair_format, func_L00_005C9F50(0x1336), func_L00_005C9F50(0x1337));
    screen->buttons[2]->vtable->set_name(screen->buttons[2], buf);
    mp_screen_set_image(screen, 4, 1, 0x35, 0x36);
    mp_screen_set_image(screen, 5, 2, 3, 0xFFFFFFFF);
    mp_screen_start_widgets(screen);
    mp_screen_set_selection(screen, 0xA, 0);
    screen->shown_member_id = -1;
    screen->selected_member_id = -1;
    screen->x36C = 0xA;
    {
        s32 one = 1;
        screen->x260 = one;
    }
    screen->x370 = 0;
    screen->unread_label->vtable->set_state(screen->unread_label, 1, 0);
    screen->unread_icon->vtable->set_state(screen->unread_icon, 1, 0);
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_label_set(screen->unread_label);
    mp_unread_message_icon_set(screen->unread_icon);
}
