#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MenuWidget MenuWidget;
typedef struct ListWidgetVtable {
    u8 _p0[0x20];
    s32 (*set_state)(MenuWidget *, s32, s32);
    u8 _p24[0x44 - 0x24];
    s32 (*get)(MenuWidget *);
    u8 _p48[0xA8 - 0x48];
    s32 (*get_selected)(MenuWidget *);
} ListWidgetVtable;

struct MenuWidget {
    u8 _p0[0x58];
    ListWidgetVtable *vt;
};

typedef struct TwoListMenu {
    u8 _p0[0xB0];
    MenuWidget *items[2];
    u8 _pB8[0x230 - 0xB8];
    s32 x230;
    u8 _p234[0x260 - 0x234];
    s32 *first_choice_out;
    s32 *second_choice_out;
    s32 controller_pad;
    u8 _p26C[0x270 - 0x26C];
    u8 x270;
    u8 x271;
} TwoListMenu;

typedef struct MpMenuManagerView {
    u8 _p0[0x118];
    s32 next_screen;
} MpMenuManagerView;

typedef struct MatchSetupSlots {
    u8 _p0[0x104];
    u8 x104[10];
    u8 x10E[10];
    u8 _p118[0x174 - 0x118];
    s32 x174[10];
} MatchSetupSlots;

typedef struct SessionStateView {
    u8 _p0[0x10];
    s32 x10;
    u8 _p14[0x250 - 0x14];
    u8 x250;
} SessionStateView;

extern s32 first_player_pad;
extern MpMenuManagerView *mp_menu_manager;
extern MatchSetupSlots *D_L00_0021E070;
extern SessionStateView online_session_state_pal;
extern s32 mp_preview_skin;
extern s32 mp_preview_model_value;

extern s32 mp_menu_pad_event(MpMenuManagerView *, s32);
extern void mp_two_list_screen_flush_slot_messages(TwoListMenu *);
extern s32 mp_room_local_slot_ordinal(TwoListMenu *, s32, s32 *);
extern void mp_menu_play_sound(s32);
extern s32 mp_screen_next_selectable_pal(TwoListMenu *, s32);
extern s32 mp_screen_previous_selectable(TwoListMenu *, s32);
extern s32 mp_screen_set_selection(TwoListMenu *, s32, s32);
extern s32 mp_screen_input_selected_widget(TwoListMenu *, s32);
extern void mp_preview_model_set_class(s32, s32);
extern void mp_preview_model_set_color(s32, s32);
extern void mp_screen_set_hint(TwoListMenu *, u32);

/* Per-frame input of the two-list screen: enables the lists according to the local player's
   slot, closes the screen on back or confirm (writing the chosen values through the output
   pointers), and calls the preview functions when a value changes. Returns whether the key was
   used. */
s32 mp_two_list_screen_input(TwoListMenu *menu, s32 key) {
    s32 buf[1];
    s32 i, local_slot, local_count;
    s32 can_edit;
    s32 v;
    s32 item;
    s32 old_value_b, old_value_a;
    s32 sound;
    MenuWidget *it;

    if (menu->controller_pad != 0 && menu->controller_pad != first_player_pad) {
        key = mp_menu_pad_event(mp_menu_manager, menu->controller_pad);
    }
    mp_two_list_screen_flush_slot_messages(menu);
    local_slot = -1;
    local_count = 0;
    for (i = 0; i < 10; i++) {
        if (D_L00_0021E070->x104[i] == online_session_state_pal.x10) {
            local_slot = i;
            local_count++;
            if (menu->controller_pad == 0 || local_count >= 2) {
                break;
            }
        }
    }
    if (D_L00_0021E070 != NULL && local_slot >= 0 && D_L00_0021E070->x10E[local_slot] == 5) {
        sound = 8;
        goto leave;
    }
    can_edit = 0;
    if (D_L00_0021E070 != NULL && local_slot >= 0) {
        v = D_L00_0021E070->x174[local_slot];
        can_edit = D_L00_0021E070->x10E[local_slot] < 6;
        mp_room_local_slot_ordinal(menu, local_slot, buf);
        if (buf[0] == 0) {
            can_edit = can_edit || (online_session_state_pal.x250 != 0 && v != -1);
        }
    }
    menu->items[0]->vt->set_state(menu->items[0], (menu->x270 != 0 && can_edit) ? 4 : 3, 0);
    menu->items[1]->vt->set_state(menu->items[1], (menu->x271 != 0 && can_edit) ? 4 : 3, 0);
    if (key == 5) {
        sound = 8;
        goto leave;
    }
    if (menu->controller_pad != 0) {
        if (key == 2) {
            item = mp_screen_next_selectable_pal(menu, -1);
            goto pick;
        }
        if (key == 1) {
            item = mp_screen_previous_selectable(menu, -1);
        pick:
            mp_screen_set_selection(menu, item, 0);
            return 1;
        }
    }
    if (key == 6) {
        if (menu->first_choice_out != NULL) {
            *menu->first_choice_out = menu->items[0]->vt->get_selected(menu->items[0]);
        }
        if (menu->second_choice_out != NULL) {
            *menu->second_choice_out = menu->items[1]->vt->get_selected(menu->items[1]);
        }
        sound = 9;
    leave:
        mp_menu_play_sound(sound);
        mp_menu_manager->next_screen = 0x2A;
        return 1;
    }
    if (mp_screen_input_selected_widget(menu, key) != 0) {
        return 1;
    }
    old_value_b = mp_preview_skin;
    old_value_a = mp_preview_model_value;
    mp_preview_skin = menu->items[1]->vt->get_selected(menu->items[1]);
    it = *(MenuWidget **)((u8 *)menu + 0xB0);
    mp_preview_model_value = it->vt->get_selected(it);
    if (old_value_b != mp_preview_skin) {
        mp_preview_model_set_class(mp_preview_skin, 0);
    }
    if (old_value_a != mp_preview_model_value) {
        mp_preview_model_set_color(mp_preview_model_value, 0);
    }
    if (menu->x230 != -1) {
        it = menu->items[menu->x230];
        mp_screen_set_hint(menu, it->vt->get(it));
    } else {
        mp_screen_set_hint(menu, 0xFFFFFFFF);
    }
    return menu->controller_pad != 0;
}
