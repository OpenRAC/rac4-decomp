#include "pal/resident_selection_menu.h"
#include "names/pal/game.h"

typedef void (*Renderer)(PalSelectionMenuList *, PalSelectionMenuRow *, s32);
typedef s32 (*Predicate)(s32);
extern s32 D_002219D8;
extern s32 D_00171BC0[];
extern u8 D_001CDB40[];
extern void func_004CA168(void);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_00506590(s32, u32);
extern void func_004A1E78(PalSelectionMenuList *, PalSelectionMenuRow *, s32, Renderer, s32, s32);
extern void func_004C9658(PalSelectionMenuList *, PalSelectionMenuRow *, s32);
extern void func_004A1F28(PalSelectionMenuList *, Predicate);
extern s32 func_004CA030(s32);
extern void func_004A1928(PalSelectionMenuList *, s32, s32);
extern void func_004A1920(PalSelectionMenuList *, s32);
extern s32 func_00506E68(s32, s32);
extern void func_0049DEA8(s32, s32, s32);
extern void func_0049DFB8(s32, s32);
extern void func_0049D138(s32, s32, s32, s32, s32);
extern s32 text_format_signed_number(char *, s32, s32);
extern s32 func_0049A9D8(void *, s32);
extern s32 func_005071B8(u32, u32);

/* Builds the shop screen: creates its widgets and item list, shows the bolt count and loads four
   images. */
void func_004C9250(void)
{
    PalSelectionMenu *state = &D_0030D188;
    PalSelectionMenuList *list = &state->list;
    s32 group;
    u32 descriptor, endDescriptor;
    state->phase = 0;
    func_004CA168();
    func_00506590(func_004A2798(&D_002219D8, 4), 1);
    func_004A1E78(list, state->rows, 64, func_004C9658, 44, 1);
    func_004A1F28(list, func_004CA030);
    func_004A1928(list, func_004A2798(&D_002219D8, 15), 0);
    func_004A1920(list, 1);
    func_00506E68(D_002219D8, list->handle);
    func_0049DEA8(0, 0, func_004A2798(&D_002219D8, 16));
    func_0049DFB8(0, 1);
    group = D_002219D8;
    func_0049D138(0, 0, group, func_004A2798(&D_002219D8, 16), 0);
    state->value = D_00171BC0[0];
    text_format_signed_number(state->text, state->value, 0);
    descriptor = (u32)D_001CDB40;
    endDescriptor = descriptor + 0x70;
    state->resources[0] = func_0049A9D8((void *)descriptor, -1);
    func_00506590(func_004A2798(&D_002219D8, 2), 1);
    func_005071B8(func_004A2798(&D_002219D8, 2), state->resources[0]);
    state->resources[1] = func_0049A9D8((void *)(descriptor - 8), -1);
    func_00506590(func_004A2798(&D_002219D8, 1), 1);
    func_005071B8(func_004A2798(&D_002219D8, 1), state->resources[1]);
    state->resources[2] = func_0049A9D8((void *)endDescriptor, -1);
    func_00506590(func_004A2798(&D_002219D8, 10), 1);
    func_005071B8(func_004A2798(&D_002219D8, 10), state->resources[2]);
    state->resources[3] = func_0049A9D8((void *)endDescriptor, -1);
    func_00506590(func_004A2798(&D_002219D8, 9), 1);
    func_005071B8(func_004A2798(&D_002219D8, 9), state->resources[3]);
    state->flag = 0;
    state->dirty = 7;
}
