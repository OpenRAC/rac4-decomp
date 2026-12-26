/* cflags: -mvu0-use-vf0-vf11 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 count;
    s32 keys[5];
} Keys;

typedef struct Widget {
    u8 pad0[0x18];
    u8 lead;
    u8 trail;
    u8 pad1A[0x58 - 0x1A];
    struct {
        u8 pad0[0x44];
        s32 (*f44)(struct Widget *);
    } *methods;
} Widget;

typedef struct {
    u8 pad0[0xB0];
    Widget *items[0x60];
    s32 focused_item;
    u8 pad234[0x265 - 0x234];
    u8 caps_lock_on;
    u8 f266;
    u8 pad267[0x274 - 0x267];
    s16 f274;
    u8 pad276[0x280 - 0x276];
    void *output_text;
    u8 pad284[0x34C - 0x284];
    s32 f34C;
    u8 pad350[4];
    s32 f354;
    u8 pad358[4];
    u8 f35C;
} MpKeyboard;

extern Keys usb_keyboard_events;
extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
extern s32 mp_screen_input_selected_widget(void *, s32);
extern s32 usb_keyboard_caps_lock_is_on(void);
extern void mp_keyboard_update_shift_state(void *, s32, s32);
extern void mp_keyboard_delete_char(void *);
extern s32 mp_keyboard_append_char(void *, u8);
extern s32 mp_keyboard_layouts_contain(s32);
extern s32 menu_charset_find_glyph(s32);
extern void mp_menu_play_sound(s32);
extern u8 *mp_keyboard_get_trimmed_text(void *);
extern void libc_strcpy(void *, void *);
extern void mp_keyboard_move_focus(void *, s32, s32);
extern void mp_screen_set_hint(void *, u32);
extern void func_L00_00741910(void *);

/* Adds a character of one or two bytes to the text: the second byte only when the first one fitted. */
static inline void put_glyph(MpKeyboard *screen, s32 glyph) {
    s32 lo = glyph & 0xFF;
    u8 hi = glyph >> 8;
    s32 ok = 1;

    if (hi & 0x80) {
        ok = mp_keyboard_append_char(screen, hi);
    }
    if (ok) {
        mp_keyboard_append_char(screen, lo);
    }
}

/* Handle one frame of the on-screen keyboard: feed the USB keys that arrived into the
 * text entry, then act on the controller command (buttons, cursor movement) or on the
 * highlighted key. Returns 1 when the command was used. */
s32 mp_keyboard_handle_input(MpKeyboard *screen, s32 event) {
    s32 i;
    s32 key;
    s32 ok;

    screen->f35C = 0;
    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    screen->f354++;
    if (mp_screen_input_selected_widget(screen, event)) {
        return 1;
    }
    if (usb_keyboard_events.count != 0) {
        screen->f35C = 1;
        for (i = 0; i < usb_keyboard_events.count; i++) {
            key = usb_keyboard_events.keys[i];
            if (key == (s32)0x80000039) {
                mp_keyboard_update_shift_state(screen, screen->f266, usb_keyboard_caps_lock_is_on());
            } else if (key == 8) {
                mp_keyboard_delete_char(screen);
            } else if (key == 0x1B) {
                /* Escape does nothing here. */
            } else if (key == 9) {
                mp_keyboard_append_char(screen, 0x20);
                mp_keyboard_append_char(screen, 0x20);
            } else if (key == 10) {
                screen->f274 = 1;
                libc_strcpy(screen->output_text, mp_keyboard_get_trimmed_text(screen));
                return 1;
            } else if (key >= 0) {
                if ((u32)(key - 0x20) < 0xE1) {
                    if (mp_keyboard_layouts_contain(key) || usb_keyboard_events.keys[i] == 0x20) {
                        put_glyph(screen, menu_charset_find_glyph(*(s16 *)&usb_keyboard_events.keys[i]));
                    }
                }
            }
        }
    }
    if ((event == 7 && screen->focused_item == 0x2F) || event == 0xB) {
        mp_menu_play_sound(0xBF);
        mp_keyboard_update_shift_state(screen, 1, 0);
        return 1;
    }
    if ((event == 7 && screen->focused_item == 0x30) || event == 0xC) {
        mp_menu_play_sound(0xBF);
        mp_keyboard_update_shift_state(screen, 0, screen->caps_lock_on ^ 1);
        return 1;
    }
    if (event == 7 && screen->focused_item == 0x31) {
        mp_menu_play_sound(0xC0);
        mp_keyboard_append_char(screen, 0x20);
        return 1;
    }
    if ((event == 7 && screen->focused_item == 0x32) || event == 0xE) {
        mp_menu_play_sound(0xC2);
        mp_keyboard_append_char(screen, 0x20);
        return 1;
    }
    if ((event == 7 && screen->focused_item == 0x33) || event == 6) {
        screen->f274 = 1;
        libc_strcpy(screen->output_text, mp_keyboard_get_trimmed_text(screen));
        return 0;
    }
    if ((event == 7 && screen->focused_item == 0x34) || event == 8) {
        if (screen->f34C == 0) {
            mp_menu_play_sound(4);
        } else {
            mp_menu_play_sound(0xC1);
        }
        mp_keyboard_delete_char(screen);
        return 1;
    }
    if (event == 7) {
        if (screen->focused_item >= 0) {
            if (screen->focused_item < 0x2F) {
                u8 lead;
                u8 trail;

                mp_menu_play_sound(0xC0);
                lead = screen->items[screen->focused_item]->lead;
                trail = screen->items[screen->focused_item]->trail;
                ok = mp_keyboard_append_char(screen, lead);
                if (lead & 0x80) {
                    if (ok) {
                        mp_keyboard_append_char(screen, trail);
                    }
                }
                return 1;
            }
        }
    }
    if (event == 3) {
        mp_menu_play_sound(0xBE);
        mp_keyboard_move_focus(screen, 0, -1);
        return 1;
    }
    if (event == 4) {
        mp_menu_play_sound(0xBE);
        mp_keyboard_move_focus(screen, 0, 1);
        return 1;
    }
    if (event == 1) {
        mp_menu_play_sound(0xBE);
        mp_keyboard_move_focus(screen, -1, 0);
        return 1;
    }
    if (event == 2) {
        mp_menu_play_sound(0xBE);
        mp_keyboard_move_focus(screen, 1, 0);
        return 1;
    }
    if (screen->focused_item != -1) {
        mp_screen_set_hint(screen, screen->items[screen->focused_item]->methods->f44(screen->items[screen->focused_item]));
    } else {
        mp_screen_set_hint(screen, -1);
    }
    func_L00_00741910(screen);
    return 0;
}
