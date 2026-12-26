#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct StagingWidget StagingWidget;
typedef struct StagingWidgetVtable {
    u8 pad0[0x1C];
    void (*draw)(StagingWidget *);
    s32 (*set_state)(StagingWidget *, s32, s32);
    void (*set_state4)(StagingWidget *, s32, s32);
    u8 pad28[0x48 - 0x28];
    void (*set_scale)(StagingWidget *, f32, f32);
    u8 pad4C[0xF4 - 0x4C];
    s32 (*get_text_buffer)(StagingWidget *);
    u8 padF8[0x13C - 0xF8];
    void (*x13C)(StagingWidget *);
} StagingWidgetVtable;
struct StagingWidget {
    u8 pad0[0x58];
    StagingWidgetVtable *vt;
    u8 pad5C[0xA8 - 0x5C];
    u8 xA8;
    u8 xA9;
    u8 padAA[0x250 - 0xAA];
    s32 x250;
    s32 x254;
    u8 pad258[0x350 - 0x258];
    s32 x350;
};

typedef struct MpStagingScreen {
    u8 pad0[0xA0];
    s32 xA0;
    u8 padA4[0xA8 - 0xA4];
    u8 xA8;
    u8 xA9;
    u8 padAA[0xB0 - 0xAA];
    StagingWidget *widgets[36];
    u8 pad140[0x240 - 0x140];
    s32 gui_id_base;
    u8 pad244[0x740 - 0x244];
    StagingWidget *text_entry;
    u8 x744;
    u8 x745;
    u8 pad746[0x748 - 0x746];
    s32 x748;
    s32 x74C;
    u8 x750;
    u8 x751;
    u8 x752;
} MpStagingScreen;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[4];
} Pairs;

typedef struct {
    u8 pad0[0x34];
    s32 *account;
} StagingOpenSession;

typedef struct {
    u8 pad0[0xB4];
    StagingWidget *text_entry;
} MpMenuManagerView;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

extern State game_settings;
extern StagingOpenSession *mp_session;
extern s32 mp_lobby_slots[];
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;
extern MpMenuManagerView *mp_menu_manager;

extern void mp_screen_setup_frame(MpStagingScreen *, s32, u32);
extern void mp_screen_start_widgets(MpStagingScreen *);
extern s32 gui_element_set_visible(s32, s32);
extern void *libc_memset(void *, s32, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text_level(s32, char *);
extern void mp_staging_reset_player_list(MpStagingScreen *);
extern void *mp_unread_message_icon_set(StagingWidget *);
extern void *mp_unread_message_label_set(StagingWidget *);
extern s32 gui_element_get_position_level(s32, f32 *, f32 *);
extern void mp_keyboard_set_position(StagingWidget *, f32, f32);
extern void mp_keyboard_set_buffer(StagingWidget *, s32);
extern void mp_keyboard_clear(StagingWidget *);
extern void voice_player_set_muted(u32, u32);

typedef struct Flag {
    u8 v;
} Flag;

static inline u8 isHost(void) {
    Flag r;
    s32 v = mp_session->account[0];
    r.v = 0;
    if (v != -1) {
        r.v = v == mp_lobby_slots[0];
    }
    return r.v;
}

/* Opens the staging screen: builds the bottom button prompts, sets the initial state of its 36
   items (host and guest see different buttons), takes over the shared text entry widget and
   places it, and marks voice for all 10 slots off. */
void mp_staging_open(MpStagingScreen *screen) {
    Pairs arr;
    Pairs t;
    f32 x;
    f32 y;
    u32 i;
    u32 k;
    s32 j;
    s32 v;
    StagingWidget *text_entry;

    mp_screen_setup_frame(screen, 0x4A, 0xFFFFFFFF);
    gui_element_set_visible(screen->gui_id_base | 0x3E, 0);
    gui_element_set_visible(screen->gui_id_base | 0x3F, 0);
    gui_element_set_visible(screen->gui_id_base | 0x3D, 0);
    mp_screen_start_widgets(screen);
    libc_memset(&t.p[0], 0, 8);
    t.p[0].a = 0x4E;
    libc_memset(&t.p[1], 0, 8);
    t.p[1].a = 0x4D;
    t.p[1].b = text_get(0x351B);
    libc_memset(&t.p[2], 0, 8);
    t.p[2].a = 0x4C;
    t.p[2].b = text_get(0x124);
    libc_memset(&t.p[3], 0, 8);
    t.p[3].a = 0x4B;
    t.p[3].b = text_get(0xCD5);
    arr = t;
    for (i = 0; i < 4; i++) {
        gui_element_set_text_level(screen->gui_id_base | arr.p[i].a, arr.p[i].b);
    }
    for (k = 0; k < 36; k++) {
        switch (k) {
        case 20: case 21: case 22: case 23: case 24: case 25: case 26: case 27:
        case 28: case 29: case 30: case 31: case 32: case 33: case 34: case 35:
            screen->widgets[k]->vt->set_state4(screen->widgets[k], 1, 0);
            break;
        case 10:
            screen->widgets[k]->vt->set_state(screen->widgets[k], 2, 0);
            break;
        case 11: case 12: case 13: case 14:
            if (isHost()) {
                screen->widgets[k]->vt->set_state4(screen->widgets[k], 4, 0);
            } else {
                screen->widgets[k]->vt->set_state4(screen->widgets[k], 0, 0);
            }
            break;
        case 15: case 16: case 17: case 18:
            if (isHost()) {
                screen->widgets[k]->vt->set_state4(screen->widgets[k], 0, 0);
            } else if (k == 15) {
                screen->widgets[k]->vt->set_state4(screen->widgets[k], 4, 0);
            } else {
                screen->widgets[k]->vt->set_state4(screen->widgets[k], 1, 0);
            }
            break;
        case 8: case 9:
            screen->widgets[k]->vt->set_state4(screen->widgets[k], 4, 0);
            break;
        default:
            screen->widgets[k]->vt->set_state4(screen->widgets[k], 2, 0);
            break;
        }
    }
    mp_staging_reset_player_list(screen);
    screen->widgets[1]->vt->set_state(screen->widgets[1], 1, 0);
    screen->widgets[0]->vt->set_state(screen->widgets[0], 1, 0);
    v = game_settings.xBD;
    if (v == 2) {
        screen->widgets[11]->vt->set_scale(screen->widgets[11], 0.9f, 0.9f);
        screen->widgets[12]->vt->set_scale(screen->widgets[12], 0.9f, 0.9f);
        screen->widgets[13]->vt->set_scale(screen->widgets[13], 0.9f, 0.9f);
        screen->widgets[14]->vt->set_scale(screen->widgets[14], 0.9f, 0.9f);
    } else if (v == 4) {
        screen->widgets[11]->vt->set_scale(screen->widgets[11], 0.9f, 0.9f);
        screen->widgets[12]->vt->set_scale(screen->widgets[12], 0.8f, 0.8f);
        screen->widgets[13]->vt->set_scale(screen->widgets[13], 0.8f, 0.8f);
        screen->widgets[14]->vt->set_scale(screen->widgets[14], 0.9f, 0.9f);
    } else {
        screen->widgets[13]->vt->set_scale(screen->widgets[13], 0.95f, 0.95f);
    }
    mp_message_prompt_dispatch_enabled = 0;
    mp_message_deferred_dispatch_enabled = 1;
    mp_unread_message_icon_set(screen->widgets[0]);
    mp_unread_message_label_set(0);
    text_entry = mp_menu_manager->text_entry;
    screen->text_entry = text_entry;
    screen->x744 = text_entry->xA8;
    screen->x745 = text_entry->xA9;
    screen->x748 = text_entry->x250;
    screen->x74C = text_entry->x254;
    text_entry->xA8 = screen->xA8;
    {
        u8 b = screen->xA9;
        screen->text_entry->xA9 = b;
    }
    screen->text_entry->vt->x13C(screen->text_entry);
    gui_element_get_position_level(screen->gui_id_base | 0x17, &x, &y);
    mp_keyboard_set_position(screen->text_entry, x, y);
    mp_keyboard_set_buffer(screen->text_entry, screen->widgets[9]->vt->get_text_buffer(screen->widgets[9]));
    screen->text_entry->x350 = 0x3F;
    mp_keyboard_clear(screen->text_entry);
    screen->x750 = 0;
    screen->x751 = 0;
    screen->text_entry->vt->draw(screen->text_entry);
    for (j = 0; j < 10; j++) {
        voice_player_set_muted(j, 0);
    }
    screen->x752 = 0;
    screen->xA0 = 0x1B;
}
