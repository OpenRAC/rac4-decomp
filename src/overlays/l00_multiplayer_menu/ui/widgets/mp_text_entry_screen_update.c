/* cflags: -mno-abicalls */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;

extern s32 libc_strcpy(void *a, void *b);
extern void mp_text_entry_refresh_shown_text(u8 *arg0);
extern s32 mp_screen_input_selected_widget(Type1 *arg0, s32 arg1);
extern void mp_profile_editor_set_preview_clip(s32, s32, s32, s32, s32);
extern void *mp_menu_manager;
extern s32 memcard_card_type[];

/* Updates the text entry screen and handles its input: copies the keyboard's text into the
   destination on accept, sets the result (1 accept, 2 cancel, 4 connection lost) and requests
   page 0x2A to go back. Returns 1 when the input was used. */
s32 mp_text_entry_screen_update(u8 *screen, s32 input) {
    u8 *linked;
    u8 *linked2;
    u8 *vt;
    u8 *entA;
    u8 *vtA;
    u8 *entB;
    u8 *vtB;
    s32 mode;
    s32 result;
    s32 ret;
    s32 marker;

    if (*(u8 *)(screen + 0x284) != 0) {
        mp_text_entry_refresh_shown_text(screen);
        *(u8 *)(screen + 0x284) = 0;
    }
    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    mode = *(s32 *)(screen + 0x230);
    if (mode == 2) {
        linked = *(u8 **)(screen + 0x268);
        vt = *(u8 **)(linked + 0x58);
        result = (*(s32 (**)(void *, s32))(vt + 0x18))(linked, input);
        linked2 = *(u8 **)(screen + 0x268);
        if (*(u8 *)(linked2 + 0x35C) == 0) {
            if (result == 0) goto after_268;
            if (input == 1 || input == mode || input == 3 || input == 4) goto block10;
        }
        libc_strcpy(screen + 0x28C, linked2 + 0x284);
        entA = *(u8 **)(screen + 0xB4);
        vtA = *(u8 **)(entA + 0x58);
        (*(void (**)(void *, void *))(vtA + 0xE8))(entA, screen + 0x28C);
        mp_text_entry_refresh_shown_text(screen);
block10:
        if (result != 0) return 1;
    }
after_268:
    if (mp_screen_input_selected_widget((Type1 *)screen, input) != 0) return 1;
    if (*(u8 *)(screen + 0x360) != 0 && memcard_card_type[0] != 2) {
        ret = 4;
        marker = 0x2A;
        goto store;
    }
    if ((input == 7 && *(s32 *)(screen + 0x230) == 3) || input == 5) {
        ret = 2;
        marker = 0x2A;
    } else {
        goto tail;
    }
store:
    *(s32 *)(screen + 0x27C) = ret;
    *(s32 *)((u8 *)mp_menu_manager + 0x118) = marker;
    return 1;
tail:
    if ((u32)(input - 6) < 2) {
        linked2 = *(u8 **)(screen + 0xB4);
        *(s32 *)(screen + 0x27C) = 1;
        vtB = *(u8 **)(linked2 + 0x58);
        libc_strcpy(*(void **)(screen + 0x288),
                      (*(u8 *(**)(void *, void *))(vtB + 0xF4))(linked2, linked2));
        *(s32 *)((u8 *)mp_menu_manager + 0x118) = 0x2A;
        return 1;
    }
    return 0;
}
