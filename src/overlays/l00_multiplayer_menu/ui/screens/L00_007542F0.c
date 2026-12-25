/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad[0xA8];
    u8 state;
} Popup_7542F0;

typedef struct {
    u8 pad[0x108];
    Popup_7542F0 *popup;
} Root_7542F0;

extern Root_7542F0 *mp_menu_manager;
s32 D_L00_002215CC = 0;

extern void func_L00_00754CF8(void *);
extern void func_L00_00754DA0(void *);
extern void func_L00_00754E10(void *);
extern s32 func_L00_00754E18(void *, s32 *);
extern void func_L00_00755970(void *);
extern void func_L00_00755A20(void *);
extern void func_L00_00755A50(void *);
extern s32 func_L00_00755AB0(void *);
extern void func_L00_0071BA48(void *, u32);

/* Runs the current page of the menu, unless a popup is active, and updates the selected slot. */
s32 func_L00_007542F0(u8 *obj, s32 arg1) {
    s32 result;
    s32 slot;
    u8 *entry;
    u8 *inner;
    Popup_7542F0 *pop;
    register Popup_7542F0 *act __asm__("$4"); /* FAKEMATCH: a pin; with an ordinary variable the zero is set before the result (which then swaps the two) or the choice becomes movn; 16 other forms. */

    result = 0;
    pop = mp_menu_manager->popup;
    act = 0;
    if (pop != 0 && pop->state == 1) {
        act = pop;
    }
    if (act != 0) {
        return 0;
    }
    switch (D_L00_002215CC) {
    case 0:
        func_L00_00754CF8(obj);
        break;
    case 1:
        func_L00_00754DA0(obj);
        break;
    case 2:
        func_L00_00754E10(obj);
        break;
    case 3:
        result = func_L00_00754E18(obj, &arg1);
        break;
    case 4:
        func_L00_00755970(obj);
        break;
    case 5:
        func_L00_00755A20(obj);
        break;
    case 6:
        func_L00_00755A50(obj);
        break;
    case 7:
        result = func_L00_00755AB0(obj);
        break;
    }
    slot = *(s32 *)(obj + 0x230);
    if (slot != -1) {
        entry = *(u8 **)(((u32)slot << 2) + obj + 0xB0);
        inner = *(u8 **)(entry + 0x58);
        func_L00_0071BA48(obj, (*(s32 (**)(u8 *))(inner + 0x44))(entry));
    } else {
        func_L00_0071BA48(obj, 0xFFFFFFFF);
    }
    return result;
}
