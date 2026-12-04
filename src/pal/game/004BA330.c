#include "pal/menu_context.h"
s32 D_0021F940 = 12059;
s32 D_0021F950 = 12643;
extern s32 D_003D9500[][13];
extern const char *func_0045E850(s32);
extern s32 func_005062D0(u32, const char *);
s32 func_004BA330(void)
{
    s32 index = func_00505B20();
    MenuContext *record = menu_context(index);
    u32 handle = func_004A1A60(&D_002218B0__pal, 100);
    s32 i;
    func_005062D0(handle, func_0045E850(*(s32 *)((u32)&D_0021F940 + (u32)record->selection * 4)));
    for (i = 0; i < 13; i++) {
        handle = func_004A1A60(&D_002218B0__pal, i + 180);
        func_005062D0(handle, func_0045E850(D_003D9500[record->selection][i]));
    }
    handle = func_004A1A60(&D_002218B0__pal, 182);
    return func_005062D0(handle, func_0045E850(*(s32 *)((u32)&D_0021F950 + (u32)record->displayMode * 4)));
}
