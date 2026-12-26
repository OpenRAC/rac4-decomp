#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

/* Resets the menu's request state, sends the words at D_002215E0 to the entry handler, then sets up the menu entries and clears the flags. */
typedef void (*VFn)(void *, s32, s32);
typedef void (*VFn1)(void *, s32);

extern void func_0069D318(void *, void *);
extern s32 func_L00_0069D028(s32, s32);
extern s32 mp_screen_start_widgets();
extern void mp_screen_setup_frame(s32 arg0, s32 arg1, u32 arg2);
extern void mp_screen_set_image(void *, s32, s32, s32, u32);
extern void *mp_menu_manager;
extern u8 D_002215E0[];
extern u8 online_session_state_short[];
extern s8 mp_profile_editor_was_opened;
extern s32 saved_local_player_count;
s8 mp_profile_menu_online_shown = 0;

/* Sets up the profile menu when it opens: resets the request state, sets the header text, puts
   the page's widgets in their starting states and clears its flags. */
void mp_profile_menu_enter(u8 *page) {
    s32 buf[2];
    s32 *text_id;
    s32 *text_ptr;
    s32 text_count;
    s32 temp_v0;
    s32 temp_a1;
    u8 *state;
    u8 *widget;

    state = online_session_state_short;
    *(s32 *)(state + 0x258) = 0;
    text_count = 0;
    *(s32 *)(state + 0x25C) = 0;
    saved_local_player_count = 1;
    *(s32 *)((u8 *)mp_menu_manager + 0x60) = 1;
    *(s32 *)(state + 0x14) = 1;
    mp_screen_setup_frame((s32)page, 0x15, 0xFFFFFFFF);
    __builtin_memcpy(buf, D_002215E0, 8);
    text_ptr = &buf[1];
    text_id = buf;
    do {
        temp_v0 = *text_id;
        text_count += 1;
        text_id += 2;
        temp_a1 = *text_ptr;
        func_0069D318((void *)(*(s32 *)(page + 0x240) | temp_v0), (void *)temp_a1);
        text_ptr += 2;
    } while (text_count == 0);

    widget = *(u8 **)(page + 0xB0);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, 2, 0);
    widget = *(u8 **)(page + 0xB8);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, 2, 0);
    widget = *(u8 **)(page + 0xBC);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, 2, 0);
    widget = *(u8 **)(page + 0xC0);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, 2, 0);
    widget = *(u8 **)(page + 0xC4);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, 2, 0);
    widget = *(u8 **)(page + 0xC8);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, 2, 0);
    widget = *(u8 **)(page + 0xCC);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, 2, 0);
    widget = *(u8 **)(page + 0xD0);
    (*(VFn1 *)(*(u8 **)(widget + 0x58) + 0x54))(widget, 0);
    widget = *(u8 **)(page + 0xD0);
    (*(VFn *)(*(u8 **)(widget + 0x58) + 0x20))(widget, (*(u8 *)(page + 0x2E0) != 0) ? 2 : 1, 0);
    widget = *(u8 **)(page + 0xD4);
    (*(VFn1 *)(*(u8 **)(widget + 0x58) + 0x54))(widget, 0);
    widget = *(u8 **)(page + 0xD8);
    (*(VFn1 *)(*(u8 **)(widget + 0x58) + 0x54))(widget, 0);
    widget = *(u8 **)(page + 0xDC);
    (*(VFn1 *)(*(u8 **)(widget + 0x58) + 0x54))(widget, 0);

    mp_screen_set_image(page, 0x45, 1, 0x13, 0x14);
    func_L00_0069D028(*(s32 *)(page + 0x240) | 0x12, 1);
    mp_screen_start_widgets(page);
    mp_profile_editor_was_opened = 0;
    *(u8 *)(page + 0x2E8) = 0;
    mp_profile_menu_online_shown = 0;
}
