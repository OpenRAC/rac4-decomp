#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct MenuItem MenuItem;

typedef struct {
    u8 pad0[0x48];
    void (*setScale)(MenuItem *, f32, f32);      /* 0x48 */
    u8 pad4C[0x8];
    void (*setMode)(MenuItem *, s32);            /* 0x54 */
    void (*setAlpha)(MenuItem *, f32, f32, s32); /* 0x58 */
} MenuItemVtbl;

struct MenuItem {
    u8 pad0[0x58];
    MenuItemVtbl *vtbl; /* 0x58 */
};

typedef struct {
    u8 pad0[0xB0];
    MenuItem *keys[0x35]; /* 0xB0 */
    u8 pad184[0xDC];
    s32 unk260;            /* 0x260 */
    u8 unk264;
    u8 caps_lock_on;
    s8 unk266;
    u8 unk267;
    u8 basic_layout;
    u8 pad269[3];
    u32 shift_layer;
    s32 layout_group;
    s16 unk274;
    u8 pad276[0xE2];
    s32 unk358;
    u8 unk35C;
} MpKeyboard;

typedef struct {
    f32 v[6];
} Floats6;

extern Floats6 mp_keyboard_tail_key_delays;
extern u8 language_setting[];
extern u8 mp_keyboard_default_layouts[];
extern u8 mp_keyboard_language_two_layouts[];
extern u8 mp_keyboard_language_three_layouts[];
extern u8 mp_keyboard_language_four_layouts[];
extern u8 mp_keyboard_language_five_layouts[];

void mp_menu_play_sound(s32);
void mp_screen_push_layer(MpKeyboard *);
void mp_screen_open_frame(MpKeyboard *, s32, u32);
void mp_keyboard_init_charset(void);
void mp_keyboard_load_layouts(u8 *, s32);
void mp_screen_start_widgets(MpKeyboard *);
void mp_keyboard_update_key_labels(MpKeyboard *);

/* Opens the keyboard screen: picks a key layout from the language byte (or the basic one when
   the screen's flag asks for it), sets up the keys and their entry animation, and resets the
   typing state. */
void mp_keyboard_open(MpKeyboard *menu) {
    Floats6 tail_delays;
    MenuItem **key;
    s32 i;

    if (menu->unk264 != 0) {
        mp_menu_play_sound(0xA);
    }
    mp_screen_push_layer(menu);
    mp_screen_open_frame(menu, 0xA3, 0xFFFFFFFF);
    mp_keyboard_init_charset();
    if (menu->basic_layout != 0) {
        menu->layout_group = 2;
        mp_keyboard_load_layouts(mp_keyboard_default_layouts, 2);
    } else {
        switch (language_setting[0]) {
        case 2:
            menu->layout_group = 3;
            mp_keyboard_load_layouts(mp_keyboard_language_two_layouts, 3);
            menu->keys[0x34]->vtbl->setScale(menu->keys[0x34], 0.9f, 0.9f);
            break;
        case 3:
            menu->layout_group = 3;
            mp_keyboard_load_layouts(mp_keyboard_language_three_layouts, 3);
            break;
        case 4:
            menu->layout_group = 3;
            mp_keyboard_load_layouts(mp_keyboard_language_four_layouts, 3);
            break;
        case 5:
            menu->layout_group = 4;
            mp_keyboard_load_layouts(mp_keyboard_language_five_layouts, 4);
            break;
        case 0:
        case 1:
        default:
            menu->layout_group = 2;
            mp_keyboard_load_layouts(mp_keyboard_default_layouts, 2);
            break;
        }
    }
    mp_screen_start_widgets(menu);
    tail_delays = mp_keyboard_tail_key_delays;
    for (i = 0, key = menu->keys; i < 0x35; key++, i++) {
        if (i < 0x2F) {
            (*key)->vtbl->setMode(*key, 0);
            (*key)->vtbl->setAlpha(*key, 1.0f, 0.0f, 0);
        } else {
            f32 v = tail_delays.v[i - 0x2F];
            (*key)->vtbl->setMode(*key, 0);
            (*key)->vtbl->setAlpha(*key, v, 0.0f, 1);
        }
    }
    menu->caps_lock_on = 0;
    menu->unk267 = 0;
    menu->unk274 = 0;
    menu->unk358 = 0;
    {
        s32 one = 1;
        menu->unk266 = one;
        menu->shift_layer = one;
    }
    mp_keyboard_update_key_labels(menu);
    menu->unk35C = 0;
    menu->unk260 = -1;
}
