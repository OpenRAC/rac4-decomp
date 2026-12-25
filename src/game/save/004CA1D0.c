#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_004CA7F0(void);
extern void func_004CA770(void);
extern s32 func_004D2360(s32);
extern void func_004D22E0(s32);
extern char *func_0045E080(s32);
extern char *text_get(s32);
extern void func_004CA798(char *, void *, s32, s32);
extern void func_00465C10(s32, s32, void *, void *);
extern void func_00465F10(s32);
extern void func_004D2248(s32, void *, s32);
extern void func_00468A78(s32);
extern void func_004660F8(s32);
extern void func_004CAFC0(void);
extern void func_004CAFE0(void);
extern void func_004CB028(void);
extern void func_004CB078(void);
extern void func_004CB0F0(void);
extern void func_004CB148(void);
extern void func_004CB198(void);
extern void func_004CB220(void);
extern void func_004CB270(void);
extern void func_004CB298(void);
extern void func_004CB348(void);
extern void func_004CB378(void);
extern u8 D_0021EE18;
extern s32 D_0023AB18[];
extern s32 save_dialog[];
s32 save_menu_mode = -1;
s32 save_dialog_answer_value = 1;

/* Shows the dialog for message mode arg0 (28 modes) and remembers the mode in `save_dialog`[0]. */
void func_004CA1D0(u32 arg0, s32 arg1)
{
    if (arg1 == 0 && func_004CA7F0() != 0) {
        func_004CA770();
    }
    if (func_004D2360(0) != 0) {
        func_004D22E0(0);
    }
    switch (arg0) {
    case 0:
        if (save_menu_mode == 1) {
            if (D_0021EE18) {
                func_004CA798(func_0045E080(0x19B), func_004CB148, 3, 1);
            } else {
                func_004CA798(func_0045E080(0x19D), func_004CAFC0, 2, 0);
            }
        } else {
            func_004CA798(func_0045E080(0x195), func_004CAFC0, 2, 0);
        }
        break;
    case 1:
        save_dialog[2] |= 1;
        break;
    case 2:
        func_004D2248(0, func_004CB198, save_dialog_answer_value);
        break;
    case 3:
        func_004D2248(0, func_004CB220, save_dialog_answer_value);
        break;
    case 5:
        func_004CA798(func_0045E080(0x1A3), func_004CAFE0, 3, 1);
        break;
    case 6:
        func_00465C10(5, 0, 0, 0);
        func_004CA798(func_0045E080(0x1AD), 0, 1, 0);
        break;
    case 7:
        func_00465F10(3);
        func_004CA798(func_0045E080(0x1B0), func_004CAFC0, 2, 0);
        break;
    case 8:
        func_00465C10(6, 0, 0, 0);
        func_004CA798(func_0045E080(0x1AF), 0, 1, 0);
        break;
    case 9:
        func_004CA798(func_0045E080(0x19F), func_004CB028, 3, 1);
        break;
    case 10:
        func_00465C10(4, 0, 0, 0);
        func_004CA798(func_0045E080(0x1AE), 0, 1, 0);
        break;
    case 11:
        func_00465F10(3);
        func_004CA798(func_0045E080(0x1B2), func_004CAFC0, 2, 0);
        break;
    case 12:
        if (D_0021EE18) {
            func_004CA798(func_0045E080(0x3784), func_004CB148, 3, 1);
        } else {
            func_004CA798(func_0045E080(0x198), func_004CAFC0, 2, 0);
        }
        break;
    case 13:
        func_004CA798(func_0045E080(0x30F2), func_004CB078, 3, 0);
        break;
    case 14:
        func_004CA798(func_0045E080(0x1A8), func_004CB078, 3, 1);
        break;
    case 15:
        func_00465C10(2, save_dialog[1], func_004CB270, func_004CB298);
        func_004CA798(func_0045E080(0x1AB), 0, 1, 0);
        break;
    case 17:
        func_00465F10(3);
        func_004CA798(func_0045E080(0x1B2), func_004CB078, 2, 0);
        break;
    case 18:
        func_004CA798(func_0045E080(0x1A1), func_004CB148, 3, 1);
        break;
    case 19:
        func_004CA798(text_get(0x19A), func_004CB148, 3, 1);
        break;
    case 21:
        func_00465C10(6, 0, 0, 0);
        func_004CA798(func_0045E080(0x1AF), 0, 1, 0);
        break;
    case 22:
        func_004CA798(func_0045E080(0x195), func_004CAFC0, 2, 0);
        break;
    case 23:
        func_004CA798(func_0045E080(0x144), func_004CB0F0, 3, 1);
        break;
    case 24:
        func_00468A78(D_0023AB18[0]);
        func_00465C10(3, save_dialog[1], func_004CB348, func_004CB378);
        func_004CA798(func_0045E080(0x1AC), 0, 1, 0);
        break;
    case 26:
        func_004660F8(D_0023AB18[0]);
        func_00465F10(3);
        func_004CA798(func_0045E080(0x1B1), func_004CB078, 2, 0);
        break;
    case 27:
        break;
    }
    save_dialog[0] = arg0;
}
