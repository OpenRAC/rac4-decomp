#include "common.h"
#include "battledome_effect_slot.h"
#include "names/game.h"

extern s32 D_00381550[];
extern s32 func_00540020(s32);
extern s32 gui_context_select(s32);
extern s32 gui_context_current(void);
extern void func_005C1B78(s32, f32);

extern f32 D_L41_00381580[];
extern s32 func_004D6EB0(void *);
extern f32 func_004D72B8(f32);
extern f32 func_004D7488(f32, f32);
extern s32 func_L00_0069FB20(s32, f32 *, f32 *);
extern s32 func_L00_0069F6B8(s32, f32, f32);

/* While a slot flag is set, pulses its effect scale or clears the slot. */
void func_L41_0040DD68(s32 index) {
    s32 saved;
    s32 which;
    f32 scale;

    if (D_375CD0[index].flag == 0) {
        return;
    }
    saved = gui_context_current();
    scale = 1.0f;
    gui_context_select(index);
    which = func_00540020(index);
    if (func_004D6EB0(&D_375CD0[index].at4) != 0) {
        D_375CD0[index].flag = 0;
    } else {
        scale = __builtin_fabsf(func_004D72B8(D_375CD0[index].at8.value) * 0.5f + 0.5f) * 0.9f + 0.1f;
        D_375CD0[index].at8.value = func_004D7488(D_375CD0[index].at8.value, 0.5235988f);
    }
    func_005C1B78(D_00381550[which], scale);
    gui_context_select(saved);
}
