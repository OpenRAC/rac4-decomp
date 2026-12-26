/* PAL version of func_L00_00729DD8: event 6 also accepts any selection when D_L00_00220DE0 is set. */
#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 mp_screen_input_selected_widget_ntsc();
extern s32 mp_screen_next_selectable(void *, s32);
extern s32 mp_screen_previous_selectable(void *, s32);
extern void mp_screen_set_selection_ntsc(void *, s32, s32);
extern s32 mp_menu_play_sound(s32 identifier);
extern void *D_L00_00220DD4;
extern u8 D_L00_00220DE0;
extern s32 memcard_card_type[];

/* Handles the prompt screen: scrolls the text, moves between items, and on a button press or
   confirmed item stores the chosen option bit at +0x260 and leaves for the next screen. Returns
   1 when the input is consumed. */
s32 mp_button_prompt_screen_update(void *screen, s32 input)
{
    s32 idx;
    s32 t;
    s32 flag;

    if (input == 1 || input == 14) {
        void *obj = *(void **)((u8 *)screen + 0xB4);
        void *vt = *(void **)((u8 *)obj + 0x58);
        s32 n = ((s32 (*)(void *))*(void **)((u8 *)vt + 0x90))(obj) - 1;
        ((void (*)(void *, s32))*(void **)((u8 *)vt + 0x88))(*(void **)((u8 *)screen + 0xB4), n);
        return 1;
    }
    if (input == 2 || input == 15) {
        void *obj = *(void **)((u8 *)screen + 0xB4);
        void *vt = *(void **)((u8 *)obj + 0x58);
        s32 n = ((s32 (*)(void *))*(void **)((u8 *)vt + 0x90))(obj) + 1;
        ((void (*)(void *, s32))*(void **)((u8 *)vt + 0x88))(*(void **)((u8 *)screen + 0xB4), n);
        return 1;
    }
    if (input == 4) {
        idx = mp_screen_next_selectable(screen, -1);
        mp_screen_set_selection_ntsc(screen, idx, 4);
        mp_menu_play_sound(5);
        return 1;
    }
    if (input == 3) {
        idx = mp_screen_previous_selectable(screen, -1);
        mp_screen_set_selection_ntsc(screen, idx, 3);
        mp_menu_play_sound(5);
        return 1;
    }
    if (mp_screen_input_selected_widget_ntsc(screen, input) == 1) {
        return 1;
    }
    if (*(u8 *)((u8 *)screen + 0x268) != 0 && memcard_card_type[0] != 2) {
        *(s32 *)((u8 *)screen + 0x260) = 0x100;
        *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
        return 1;
    }
    if (input == 7 && *(s32 *)((u8 *)screen + 0x264) < 3
        && *(s32 *)(*(u8 **)((u8 *)screen + 0xC0) + 4) == 2) {
        *(s32 *)((u8 *)screen + 0x260) = 4;
        *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
        return 1;
    }
    if (input == 5 && *(s32 *)((u8 *)screen + 0x264) == 2
        && *(s32 *)(*(u8 **)((u8 *)screen + 0xC4) + 4) == 2) {
        *(s32 *)((u8 *)screen + 0x260) = 0x10;
        *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
        return 1;
    }
    if (input == 8 && *(s32 *)((u8 *)screen + 0x264) == 2) {
        if (*(s32 *)(*(u8 **)((u8 *)screen + 0xB8) + 4) == 2) {
            *(s32 *)((u8 *)screen + 0x260) = 1;
            *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
            return 1;
        }
        if (*(s32 *)(*(u8 **)((u8 *)screen + 0xC8) + 4) == 2) {
            *(s32 *)((u8 *)screen + 0x260) = input;
            *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
            return 1;
        }
        if (*(s32 *)(*(u8 **)((u8 *)screen + 0xD0) + 4) == 2) {
            *(s32 *)((u8 *)screen + 0x260) = 0x40;
            *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
            return 1;
        }
    }
    if (input == 6 && (*(s32 *)((u8 *)screen + 0x264) == 2 || D_L00_00220DE0 != 0)) {
        if (*(s32 *)(*(u8 **)((u8 *)screen + 0xBC) + 4) == 2) {
            *(s32 *)((u8 *)screen + 0x260) = 2;
            *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
            return 1;
        }
        if (*(s32 *)(*(u8 **)((u8 *)screen + 0xCC) + 4) == 2) {
            *(s32 *)((u8 *)screen + 0x260) = 0x20;
            *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
            return 1;
        }
        if (*(s32 *)(*(u8 **)((u8 *)screen + 0xD4) + 4) == 2) {
            *(s32 *)((u8 *)screen + 0x260) = 0x80;
            *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
            return 1;
        }
    }
    if (input == 7) {
        t = *(s32 *)((u8 *)screen + 0x230);
        flag = 0;
        if (t == 2) {
            *(s32 *)((u8 *)screen + 0x260) = 1;
            flag = 1;
        } else if (t == 3) {
            *(s32 *)((u8 *)screen + 0x260) = 2;
            flag = 1;
        } else if (t == 4) {
            *(s32 *)((u8 *)screen + 0x260) = 4;
            flag = 1;
        } else if (t == 5) {
            *(s32 *)((u8 *)screen + 0x260) = 0x10;
            flag = 1;
        } else if (t == 6) {
            *(s32 *)((u8 *)screen + 0x260) = 8;
            flag = 1;
        } else if (t == 7) {
            *(s32 *)((u8 *)screen + 0x260) = 0x20;
            flag = 1;
        } else if (t == 8) {
            *(s32 *)((u8 *)screen + 0x260) = 0x40;
            flag = 1;
        } else if (t == 9) {
            *(s32 *)((u8 *)screen + 0x260) = 0x80;
            flag = 1;
        }
        if (flag == 1) {
            *(s32 *)((u8 *)D_L00_00220DD4 + 0x118) = 0x2A;
            return 1;
        }
        return 0;
    }
    if (input == 5) {
        if (*(s32 *)((u8 *)screen + 0x264) >= 2) {
            return 1;
        }
    }
    return 0;
}
