/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x8];
    s32 f8;
};
struct Type1 {
    char _p0[0x80];
    Type2 *f80;
    char _p84[0x2C];
    void *fB0;
    char _pB4[0xC];
    s32 fC0;
    char _pC4[0x14];
    s32 fD8;
    char _pDC[0x4];
    s32 fE0;
};

s32 func_01EF0550(s32, s32);
void func_01EF0B14(s32, s32);
s32 func_01EF3748(void *);
extern s32 D_0016FF60[];
extern s32 D_00170F90[];

/* Destroys a list box: releases its timer and item arrays, and frees the list box when bit 0 of
   `flags` is set. */
void ui_list_box_destruct(Type1 *list, s32 flags) {
    s32 item_ids;
    s32 timer;
    s32 items;

    list->fB0 = D_00170F90;
    timer = list->fD8;
    if (timer != 0) {
        func_01EF0B14(timer, 3);
    }
    items = list->fC0;
    if (items != 0) {
        func_01EF0550(list->f80->f8, items);
    }
    item_ids = list->fE0;
    if (item_ids != 0) {
        func_01EF0550(list->f80->f8, item_ids);
    }
    list->fB0 = D_0016FF60;
    if (flags & 1) {
        func_01EF3748(list);
    }
}
