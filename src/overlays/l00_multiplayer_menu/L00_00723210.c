/* cflags: @ee29 -O2 -G0 -mno-split-addresses */
#include "common.h"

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

extern Type2 *D_002233A4[];
extern Type4 *D_00220D14[];

static inline Type4 *current_menu(void) {
    return D_00220D14[0];
}

static inline Type3 *ready(Type4 *base) {
    Type3 *obj = base->f108;
    Type3 *selected = 0;
    if (obj != 0 && obj->fA8 == 1) {
        selected = obj;
    }
    return selected;
}

/* Sets state 8 (or 5 when the table's first word is not negative) at +0x11C
   when the object at +0x108 is not ready. Returns whether either case applied.
   C adapted from rac3-decomp func_L39_00695FC0. */
s32 func_L00_00723210(void) {
    Type1 *table = D_002233A4[0]->f3C;
    Type4 *base = D_00220D14[0];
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
