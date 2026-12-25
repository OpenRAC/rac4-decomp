#include "pal/menu_selection_0030A260.h"
#include "names/pal/game.h"

typedef s32 (*Predicate)(s32 index);
extern u8 D_001CDB20[];
extern s32 D_00221890;
extern s32 gui_context_current(void);
extern void func_004B9B40(void);
extern s32 func_0049A9D8(void *descriptor, s32 owner);
extern s32 func_004A2798(s32 *group, s32 index);
extern s32 func_00506590(s32 handle, u32 value);
extern s32 func_005071B8(u32 handle, u32 resource);
extern void func_004B9818(void);
extern s32 func_00498280(s32 *selected, s32 count, Predicate predicate);
extern s32 func_004B97F8(s32 index);
extern void func_0049DEA8(s32 context, s32 index, s32 handle);
extern void func_0049DFB8(s32 context, s32 count);
extern void func_0049D138(s32 context, s32 index, s32 group, s32 handle, s32 mode);
extern void func_0049CFC8(s32 context, s32 count);
extern void func_004B98D0(void);

/* Builds the six-tab options page for the current player: creates it, loads its two images, lets
   every tab draw itself, selects the first enabled tab and sets up the page's selector and
   buttons. */
void func_004B8D68(void)
{
    s32 context = gui_context_current();
    PalResidentOptionState *state = pal_resident_option_state(context);
    u32 descriptor;
    PalResidentOptionAction action;
    s32 group;

    func_004B9B40();
    descriptor = (u32)D_001CDB20;
    state->first = func_0049A9D8((void *)descriptor, -1);
    func_00506590(func_004A2798(&D_00221890, 1), 1);
    func_005071B8((u32)func_004A2798(&D_00221890, 1), (u32)state->first);
    descriptor += 0x18;
    state->second = func_0049A9D8((void *)descriptor, -1);
    func_00506590(func_004A2798(&D_00221890, 2), 1);
    func_005071B8((u32)func_004A2798(&D_00221890, 2), (u32)state->second);
    state->phase = 1;
    state->selected = 0;
    do {
        func_004B9818();
        action = *(PalResidentOptionAction *)((u32)&D_L00_004CA688[0].action + (u32)state->selected * sizeof(PalResidentOption));
        action(0);
        state->selected = (s32)((u32)state->selected + 1u);
    } while (state->selected < 6);
    func_00498280(&state->selected, 6, func_004B97F8);
    func_0049DEA8(context, 0, func_004A2798(&D_00221890, 16));
    func_0049DFB8(context, 1);
    group = D_00221890;
    func_0049D138(context, 0, group, func_004A2798(&D_00221890, 16), 0);
    func_0049CFC8(context, 1);
    func_004B98D0();
}
