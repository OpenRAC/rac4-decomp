#include "common.h"
#include "names/levels.h"

extern s32 mp_menu_play_sound(s32 identifier);

/* Steps the value up on right or cross and down on left, wrapping within the range (with 0 as an
   extra value when enabled), plays a menu sound and returns 1 if handled. */
s32 mp_spinner_input(void *spinner, s32 event) {
    u8 *p = (u8 *)spinner;
    s32 result = 0;
    s32 cur = *(s32 *)(p + 0x60);

    *(s32 *)(p + 0x64) = cur;
    if (event == 4 || event == 7) {
        if (cur == 0 && *(s32 *)(p + 0x68) > 0) {
            *(s32 *)(p + 0x60) = *(s32 *)(p + 0x68);
        } else {
            *(s32 *)(p + 0x60) = *(s32 *)(p + 0x60) + *(s32 *)(p + 0x70);
            if (*(s32 *)(p + 0x6C) < *(s32 *)(p + 0x60)) {
                if (*(u8 *)(p + 0x74) == 1 && *(s32 *)(p + 0x68) > 0) {
                    *(s32 *)(p + 0x60) = 0;
                } else {
                    *(s32 *)(p + 0x60) = *(s32 *)(p + 0x68);
                }
            }
        }
        mp_menu_play_sound(6);
        result = 1;
    } else if (event == 3) {
        if (cur == 0 && *(s32 *)(p + 0x68) > 0) {
            *(s32 *)(p + 0x60) = *(s32 *)(p + 0x6C);
        } else {
            *(s32 *)(p + 0x60) = *(s32 *)(p + 0x60) - *(s32 *)(p + 0x70);
            if (*(s32 *)(p + 0x60) < *(s32 *)(p + 0x68)) {
                if (*(u8 *)(p + 0x74) == 1 && *(s32 *)(p + 0x68) > 0) {
                    *(s32 *)(p + 0x60) = 0;
                } else {
                    *(s32 *)(p + 0x60) = *(s32 *)(p + 0x6C);
                }
            }
        }
        mp_menu_play_sound(6);
        result = 1;
    }
    return result;
}
