/* cflags: -fno-gcse */
#include "pal/menu_selection_0030A260.h"

extern s32 D_L00_00221890;
extern s32 func_00505B20(void);
extern s32 func_004A1A60(s32 *, s32);
extern void func_0049C158(s32, s32, s32, s32);
extern s32 func_00505328(s32, u32);

/* Draw the active choice and apply the selected tint to its two labels. */
void func_004B98D0(void)
{
    s32 context = func_00505B20();
    s32 selected;

    selected = D_L00_00310060[context].selected;
    func_0049C158(context, 0, func_004A1A60(&D_L00_00221890, D_L00_004CA688[selected].first), 0);
    func_00505328(func_004A1A60(&D_L00_00221890, D_L00_004CA688[selected].second), 0x80D0D0D0);
    func_00505328(func_004A1A60(&D_L00_00221890, D_L00_004CA688[selected].third), 0x80D0D0D0);
}
