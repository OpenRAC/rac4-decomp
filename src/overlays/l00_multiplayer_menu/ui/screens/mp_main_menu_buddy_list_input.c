#include "common.h"
#include "names/levels.h"

extern s32 mp_screen_set_selection(void *arg0, s32 arg1, s32 arg2);
extern void func_L00_007647B0(s32 arg0);

typedef struct Vt {
    u8 p0[0x20];
    void (*f20)(void *, s32, s32);
    u8 p24[0x70];
    s32 (*f94)(void *);
    u8 p98[0xC];
    void (*fA4)(void *, s32);
    s32 (*fA8)(void *);
} Vt;

typedef struct Item {
    u8 p0[0x58];
    Vt *f58;
} Item;

typedef struct Obj {
    u8 p0[0xB0];
    Item *slots[0x60];
    s32 selected_item;
    u8 p234[0x3C];
    s32 previous_selection;
    u8 p274[0x470];
    s32 buddy_count;
} Obj;

/* Handles focus input for the buddy list in slot 12 of the main menu: inputs 3 and 4 move the
   focus to or from the list, and inputs 1 and 2 wrap the cursor at either end. Returns 1 when it
   consumed the input. */
s32 mp_main_menu_buddy_list_input(Obj *screen, s32 input) {
    Item *item;
    Item **slots;
    Item **p;
    s32 temp;

    if ((u32)(input - 3) < 2) {
        if (screen->selected_item == 0xC) {
            func_L00_007647B0(0x77);
            mp_screen_set_selection(screen, screen->previous_selection, 0);
            item = screen->slots[12];
            item->f58->f20(item, 2, 0);
            return 1;
        }
        if (screen->buddy_count > 0) {
            func_L00_007647B0(0x76);
            item = screen->slots[12];
            item->f58->f20(item, 4, 0);
            mp_screen_set_selection(screen, 0xC, 0);
            return 1;
        }
    }
    if (screen->selected_item != 0xC) {
        return 0;
    }
    if (input == 1) {
        item = screen->slots[12];
        slots = screen->slots;
        if (item->f58->fA8(item) == 0) {
            func_L00_007647B0(0x79);
            p = &slots[screen->selected_item];
            item = *p;
            item->f58->fA4(item, screen->buddy_count - 1);
            return 1;
        }
    }
    if (input == 2) {
        item = screen->slots[screen->selected_item];
        temp = item->f58->fA8(item);
        item = screen->slots[screen->selected_item];
        if (temp != item->f58->f94(item) - 1) {
            return 0;
        }
        func_L00_007647B0(0x79);
        item = screen->slots[screen->selected_item];
        item->f58->fA4(item, 0);
        return 1;
    }
    return 0;
}
