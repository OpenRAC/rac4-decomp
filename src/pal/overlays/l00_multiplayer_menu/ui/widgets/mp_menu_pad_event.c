#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct PadRecord {
    u8 pad0[0x1C0];
    s32 buttons_held;
    s32 buttons_pressed;
    u8 pad1C8[0x5C0 - 0x1C8];
} PadRecord;

typedef struct MenuManager {
    u8 pad0[0x108];
    s32 x108;
} MenuManager;

extern PadRecord main_pad[];
extern s32 mp_menu_repeat_event[];
extern s32 mp_menu_repeat_timer[];
extern s32 mp_menu_repeat_step[];
extern s32 mp_menu_repeat_delays[];

/* Turns the pad's buttons into a menu event code (1-4 d-pad, 5 triangle, 6 circle, 7 cross, up
   to 16) with auto-repeat whose delay comes from a table. */
s32 mp_menu_pad_event(MenuManager *manager, PadRecord *pad) {
    s32 i = pad - main_pad;
    s32 r = 0;
    s32 *b;
    s32 *c;

    if (manager->x108 != 0) {
        if (pad->buttons_pressed & 0x40) {
            r = 7;
        } else if (pad->buttons_pressed & 0x10) {
            r = 5;
        } else if (pad->buttons_held & 0x1000) {
            r = 1;
        } else if (pad->buttons_held & 0x4000) {
            r = 2;
        } else if (pad->buttons_held & 0x8000) {
            r = 3;
        } else if (pad->buttons_held & 0x2000) {
            r = 4;
        } else if (pad->buttons_pressed & 0x80) {
            r = 8;
        } else if (pad->buttons_pressed & 0x20) {
            r = 6;
        } else if (pad->buttons_pressed & 0x100) {
            r = 9;
        } else if (pad->buttons_pressed & 0x800) {
            r = 10;
        } else if (pad->buttons_pressed & 0x4) {
            r = 11;
        } else if (pad->buttons_pressed & 0x1) {
            r = 12;
        } else if (pad->buttons_pressed & 0x200) {
            r = 13;
        } else if (pad->buttons_pressed & 0x8) {
            r = 14;
        } else if (pad->buttons_pressed & 0x2) {
            r = 15;
        } else if (pad->buttons_pressed & 0x400) {
            r = 16;
        } else {
            r = 0;
        }
        if (r == mp_menu_repeat_event[i]) {
            b = &mp_menu_repeat_timer[i];
            if (*b <= 0 || --*b <= 0) {
                c = &mp_menu_repeat_step[i];
                if (*c < 6) {
                    *c += 1;
                }
                *b = mp_menu_repeat_delays[*c];
            } else {
                r = 0;
            }
        } else {
            mp_menu_repeat_step[i] = 0;
            mp_menu_repeat_timer[i] = mp_menu_repeat_delays[0];
            mp_menu_repeat_event[i] = r;
        }
    }
    return r;
}
