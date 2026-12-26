#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*set_state)(VObj *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x7C - 0x4C];
    void (*clear_lines)(VObj *);
    u8 pad80[0xA0 - 0x80];
    void (*set_always_active)(VObj *, s32);
    u8 padA4[0xE4 - 0xA4];
    void (*xE4)(VObj *);
    void (*xE8)(VObj *, s32);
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
    VObj *xBC;
    VObj *friend_list;
    VObj *xC4;
    VObj *xC8;
    VObj *xCC;
    VObj *xD0;
    VObj *stat_rows[11];
    VObj *x100;
    VObj *x104;
    VObj *x108;
    VObj *x10C;
    VObj *x110;
    u8 pad114[0x240 - 0x114];
    s32 widget_id_base;
    u8 pad244[0x260 - 0x244];
    s32 x260;
} Obj;

typedef struct {
    u8 pad0[0xBD];
    u8 xBD;
} State;

typedef struct {
    s32 x0;
    u8 pad4[0x14];
} Ent;

extern State game_settings;
extern Ent D_001E0CF0[];
extern u8 mp_message_prompt_dispatch_enabled;
extern u8 mp_message_deferred_dispatch_enabled;

extern void mp_screen_setup_frame_pal(Obj *, s32, u32);
extern void mp_gui_element_move_by(s32, f32, f32);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern void mp_screen_start_widgets(Obj *);
extern s32 text_get(s32);
extern void mp_player_list_screen_clear_rows(Obj *);
extern s32 mp_unread_message_icon_set(VObj *);
extern void mp_unread_message_label_set(VObj *);

/* Enters the player list screen: sets the frame and widgets, hides the eleven stat rows, enables
   one button if any of 11 entries is set, and gives the list and another widget input focus. */
void mp_player_list_screen_enter(Obj *screen) {
    s32 i;
    s32 found;
    s32 t;
    Ent *e;

    mp_screen_setup_frame_pal(screen, 0x36, 0xFFFFFFFF);
    if (game_settings.xBD == 4) {
        mp_gui_element_move_by(screen->widget_id_base | 0x38, -0.01f, 0.0f);
    }
    mp_screen_set_image(screen, 2, 1, 0x32, 0x33);
    mp_screen_set_image(screen, 3, 2, 3, 4);
    gui_element_set_visible(screen->widget_id_base | 0x23, 0);
    gui_element_set_visible(screen->widget_id_base | 0x24, 0);
    gui_element_set_visible(screen->widget_id_base | 0x22, 0);
    mp_screen_start_widgets(screen);
    if (game_settings.xBD == 3) {
        f32 s = 0.9f;
        screen->x10C->vtable->x48(screen->x10C, s, s);
        screen->x110->vtable->x48(screen->x110, s, s);
    } else if (game_settings.xBD == 5) {
        screen->x110->vtable->xE8(screen->x110, text_get(0x23C1));
    }
    screen->friend_list->vtable->clear_lines(screen->friend_list);
    screen->friend_list->vtable->set_state(screen->friend_list, 3, 0);
    screen->friend_list->vtable->set_always_active(screen->friend_list, 1);
    screen->xB8->vtable->set_state(screen->xB8, 1, 0);
    for (i = 0; i < 11; i++) {
        screen->stat_rows[i]->vtable->xE4(screen->stat_rows[i]);
    }
    screen->x104->vtable->set_state(screen->x104, 1, 0);
    found = 0;
    e = D_001E0CF0;
    do {
        t = e->x0 >= 0;
        t |= found;
        found = t != 0;
        if (found) {
            break;
        }
        e++;
    } while ((s32)e < (s32)&D_001E0CF0[11]);
    if (found) {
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
