#include "common.h"
#include "names/levels.h"

extern void mp_menu_play_sound(s32);

typedef struct Part Part;
typedef struct {
    u8 pad0[0x20];
    void (*setMode)(Part *, s32, s32);
} PartVt;
struct Part {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0x58 - 0x8];
    PartVt *vt;
};

typedef struct {
    u8 pad0[0xB0];
    Part *parts[96];
    s32 cur;
} Menu;

/* Moves the menu cursor one item back (dir 1) or forward (dir 2) within lo to hi, skipping
   nothing: it only moves onto an item whose state is neither 0 nor 1, and plays a different
   sound when blocked. Always returns 1. */
s32 mp_menu_move_cursor(Menu *menu, s32 dir, s32 lo, s32 hi) {
    s32 delta;
    s32 next;
    s32 state;

    delta = 1;
    if (dir == 1) {
        delta = -1;
    } else if (dir != 2) {
        delta = 0;
    }
    next = menu->cur + delta;
    if (next >= lo && next <= hi) {
        state = menu->parts[next]->state;
        if (state != 0) {
            if (state != 1) {
                mp_menu_play_sound(3);
                menu->parts[menu->cur]->vt->setMode(menu->parts[menu->cur], 2, 0);
                menu->cur = next;
                goto out;
            }
        }
    }
    if (next < lo || next > hi) {
        mp_menu_play_sound(4);
    } else {
        state = menu->parts[next]->state;
        if (state != 0) {
            if (state != 1) {
                goto out;
            }
        }
        mp_menu_play_sound(4);
    }
out:
    return 1;
}
