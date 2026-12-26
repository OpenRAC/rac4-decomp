#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(VObj *, s32, s32);
    u8 pad24[0x7C - 0x24];
    void (*clear_lines)(VObj *);
    u8 pad80[0xA0 - 0x80];
    void (*set_always_active)(VObj *, s32);
    u8 padA4[0xE4 - 0xA4];
    void (*xE4)(VObj *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *vtable;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *unread_icon;
    VObj *unread_label;
    VObj *xB8;
    u8 padBC[0xC0 - 0xBC];
    VObj *friend_list;
    u8 padC4[0xCC - 0xC4];
    VObj *xCC;
    u8 padD0[0xD4 - 0xD0];
    VObj *stat_rows[11];
    VObj *x100;
    VObj *x104;
    u8 pad108[0x240 - 0x108];
    s32 widget_id_base;
    u8 pad244[0x260 - 0x244];
    s32 x260;
} Obj;

typedef struct {
    s32 player_id;
    u8 pad4[0x14];
} Slot;

extern u8 mp_message_prompt_dispatch_enabled;
extern u8 mp_message_deferred_dispatch_enabled;
extern Slot mp_listed_players[];

extern void mp_screen_setup_frame(Obj *, s32, u32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void mp_screen_start_widgets(Obj *);
extern s32 mp_unread_message_icon_set(VObj *);
extern void mp_unread_message_label_set(VObj *);
extern void mp_player_list_screen_clear_rows(Obj *);

/* Enters the player list screen: sets the frame and widgets, hides the eleven stat rows, enables
   one button if any of 11 entries is set, and gives the list and another widget input focus. */
void mp_player_list_screen_enter(Obj *screen) {
    s32 i;
    s32 j;
    u32 t;
    s32 any_entry;

    mp_screen_setup_frame(screen, 0x36, 0xFFFFFFFF);
    mp_screen_set_image(screen, 2, 1, 0x32, 0x33);
    mp_screen_set_image(screen, 3, 2, 3, 4);
    gui_element_set_visible(screen->widget_id_base | 0x23, 0);
    gui_element_set_visible(screen->widget_id_base | 0x24, 0);
    gui_element_set_visible(screen->widget_id_base | 0x22, 0);
    mp_screen_start_widgets(screen);
    screen->friend_list->vtable->clear_lines(screen->friend_list);
    screen->friend_list->vtable->set_state(screen->friend_list, 3, 0);
    screen->friend_list->vtable->set_always_active(screen->friend_list, 1);
    screen->xB8->vtable->set_state(screen->xB8, 1, 0);
    for (i = 0; i < 11; i++) {
        screen->stat_rows[i]->vtable->xE4(screen->stat_rows[i]);
    }
    screen->x104->vtable->set_state(screen->x104, 1, 0);
    any_entry = 0;
    for (j = 0; !any_entry && j < 11; j++) {
        t = (u32)~mp_listed_players[j].player_id >> 31;
        t |= any_entry;
        any_entry = t != 0;
    }
    if (any_entry) {
        screen->xCC->vtable->set_state(screen->xCC, 4, 0);
    } else {
        screen->xCC->vtable->set_state(screen->xCC, 3, 0);
    }
    mp_player_list_screen_clear_rows(screen);
    screen->unread_label->vtable->set_state(screen->unread_label, 1, 0);
    screen->unread_icon->vtable->set_state(screen->unread_icon, 1, 0);
    mp_message_deferred_dispatch_enabled = 1;
    mp_message_prompt_dispatch_enabled = 1;
    mp_unread_message_label_set(screen->unread_label);
    mp_unread_message_icon_set(screen->unread_icon);
    screen->x260 = -1;
}
