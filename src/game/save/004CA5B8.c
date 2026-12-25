#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x10];
} Type30E9D8;

extern s32 index_step_previous(s32 *current, s32 count, s32 (*predicate)(void));
extern s32 func_00497628(s32 *current, s32 count, s32 (*predicate)(void));
extern s32 func_004983E8(s32 arg0);
extern void func_004CA1D0(s32 arg0, s32 arg1);
extern void func_004CA850(void);
extern void func_004CAEC0(s32 arg0);
extern void func_004CAEC8(s32 index);
extern s32 func_004CAF30(s32 arg0);
extern s32 func_004CAF90(void);
extern void func_004E0858(void);
extern s32 func_004E21D8(u32 index, s32 param_a, s32 param_b);

s32 save_menu_mode = -1;
s32 save_dialog_answer_value = 1;
extern u8 D_0021EE18;
extern s32 memcard_state[][8];
extern Type30E9D8 save_dialog;

/* Handles the buttons on the save slot list: cancel leaves, confirm picks the next dialog state
   from the save/load mode and whether the slot is used, and up/down move the selected slot. */
void func_004CA5B8(void) {
    s32 result = 0;
    s32 flag;
    s32 next_state;

    switch (func_004983E8(6)) {
    case 2:
    case 13:
        func_004CA850();
        break;
    case 1:
        flag = save_menu_mode;
        if (flag == 1) {
            if (func_004CAF30(save_dialog.unk4) != 0) {
                func_004E21D8(14, 0, 0);
                func_004CA1D0(14, 0);
                break;
            }
            if (D_0021EE18 != 0) {
                save_dialog_answer_value = flag;
                func_004CA1D0(2, 0);
            } else {
                next_state = 13;
                goto set_mode;
            }
        } else if (D_0021EE18 != 0) {
            save_dialog_answer_value = memcard_state[save_dialog.unk4][19];
            func_004CA1D0(2, 0);
        } else {
            next_state = 23;
        set_mode:
            func_004CA1D0(next_state, 0);
        }
        func_004E21D8(7, 0, 0);
        break;
    case 5:
        func_004CAEC0(save_dialog.unk4);
        result = index_step_previous(&save_dialog.unk4, 4, func_004CAF90);
        func_004CAEC8(save_dialog.unk4);
        break;
    case 6:
        func_004CAEC0(save_dialog.unk4);
        result = func_00497628(&save_dialog.unk4, 4, func_004CAF90);
        func_004CAEC8(save_dialog.unk4);
        break;
    }
    if (result != 0) {
        func_004E21D8(0, 0, 0);
        func_004E0858();
    }
}
