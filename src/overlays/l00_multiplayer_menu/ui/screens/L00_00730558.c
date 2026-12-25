#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct Widget Widget;

typedef struct {
    char _p0[0x1C];
    s32 f1C;
} Entry730558;

typedef struct {
    char _p0[0x4];
    s32 count;
    Entry730558 **entries;
} List730558;

typedef struct {
    char _p0[0x20];
    void (*f20)(Widget *, s32, s32);
    char _p24[0x4];
    void (*f28)(Widget *, const char *);
} WidgetMethods;

struct Widget {
    char _p0[0x4C];
    s32 f4C;
    char _p50[0x8];
    WidgetMethods *f58;
};

typedef struct {
    char _p0[0xB0];
    Widget *fB0[16];
    char _pF0[0xCBC - 0xF0];
    s32 fCBC;
    s32 fCC0;
} Menu730558;

typedef struct {
    char _p0[0x44];
    s32 f44;
} Session730558;

extern Session730558 *mp_session;
extern char D_00220F70[];

extern List730558 *mp_game_list_front_queue(s32);

/* Moves the page back until it holds an entry. */
static inline s32 clamp_page(Menu730558 *menu) {
    while (menu->fCC0 != 0 && menu->fCC0 >= menu->fCBC) {
        menu->fCC0 -= 16;
    }
    return 1;
}

/* Fills the sixteen rows of the list from the current page on, and blanks the rows past the last entry. */
void func_L00_00730558(Menu730558 *menu) {
    List730558 *list;
    s32 i;

    if (mp_session == 0) {
        list = mp_game_list_front_queue(0);
    } else {
        list = mp_game_list_front_queue(mp_session->f44);
    }
    if (list != 0) {
        menu->fCBC = list->count;
        if (clamp_page(menu)) {
            for (i = menu->fCC0; i < menu->fCC0 + 16 && i < menu->fCBC; i++) {
                menu->fB0[i % 16]->f58->f20(menu->fB0[i % 16], 4, 0);
                menu->fB0[(i) % 16]->f58->f28(menu->fB0[(i) % 16], (char *)list->entries[i] + 0x60);
                menu->fB0[(i) % 16]->f4C = list->entries[i]->f1C;
            }
            for (; i < menu->fCC0 + 16; i++) {
                menu->fB0[i % 16]->f58->f20(menu->fB0[i % 16], 1, 0);
                menu->fB0[i % 16]->f58->f28(menu->fB0[i % 16], D_00220F70);
                menu->fB0[i % 16]->f4C = 0;
            }
        }
    } else {
        menu->fCBC = 0;
        menu->fCC0 = 0;
    }
}
