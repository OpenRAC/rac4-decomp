/*
 * SIZE ours 232 / disc 240. The action-0 return and slot scan have different delay-slot scheduling.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_0075B3A8 nonmatching/l00_multiplayer_menu/func_L00_0075B3A8.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x1C4];
    s32 f1C4;
    u8 pad1[0x391];
    u8 f559;
    u8 pad2[0x66];
} Slot;
extern Slot D_1EE600[];
extern Slot *D_0021DDD8;
extern Slot *D_0021DDDC;
extern void func_L00_0075C8F8(u8 *, s32);

/* Initializes the slot table or selects the first eligible active slot. */
Slot *func_L00_0075B3A8(u8 *menu, s32 action, s32 value) {
    s32 i;
    Slot *slot;
    Slot *result = NULL;
    if (action == 0) {
        if (D_0021DDD8 == NULL) {
            D_0021DDD8 = D_1EE600;
        }
        result = D_0021DDD8;
    } else if (action == 1) {
        if (D_0021DDDC != NULL && D_1EE600[0].f559 == 0) {
            func_L00_0075C8F8(menu, value);
            D_0021DDDC = NULL;
        }
        if (D_0021DDDC == NULL) {
            slot = &D_1EE600[1];
            i = 1;
            do {
                if (slot->f559 != 0 && (slot->f1C4 & 0x6F) != 0) {
                    D_0021DDDC = slot;
                    *(s32 *)(menu + 0x2A0) = i;
                    break;
                }
                slot++;
                i++;
            } while (i < 8);
        }
        result = D_0021DDDC;
    }
    return result;
}
