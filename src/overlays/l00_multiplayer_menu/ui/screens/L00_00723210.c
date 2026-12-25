/* cflags: @ee29 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    u8 pad04[0x30 - 0x04];
    u8 f30;
} Type1;

typedef struct {
    u8 pad00[0x3C];
    Type1 *f3C;
} Type2;

typedef struct {
    u8 pad00[0xA8];
    u8 fA8;
} Type3;

typedef struct {
    u8 pad00[0x108];
    Type3 *f108;
    u8 pad10C[0x11C - 0x10C];
    s32 f11C;
} Type4;

extern Type2 *mp_session[];
extern Type4 *mp_menu_manager[];

static inline Type4 *current_menu(void) {
    return mp_menu_manager[0];
}

static inline Type3 *ready(Type4 *base) {
    Type3 *obj = base->f108;
    Type3 *selected = 0;
    if (obj != 0 && obj->fA8 == 1) {
        selected = obj;
    }
    return selected;
}

/* Switches screens when the player turns out to lead a clan (state 8) or to belong to one (state
   5), unless a message box is open. Returns whether either applies. C adapted from rac3-decomp's func_L39_00695FC0. */
s32 func_L00_00723210(void) {
    Type1 *table = mp_session[0]->f3C;
    Type4 *base = mp_menu_manager[0];
    Type4 *menu = current_menu();

    if (table->f30 != 0) {
        if (ready(menu) == 0) {
            menu->f11C = 8;
        }
        return 1;
    }
    if (table->f0 >= 0) {
        if (ready(menu) == 0) {
            base->f11C = 5;
        }
        return 1;
    }
    return 0;
}
