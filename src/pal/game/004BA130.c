#include "pal/menu_context.h"

extern s32 D_001CDB20;
extern void func_004BA598(void);
extern void func_004BA330(void);
extern s32 func_0049A9D8(s32, s32);
extern void func_00506590(s32, s32);
extern void func_005071B8(s32, s32);
extern void func_0049E040(s32, s32, s32);
extern void func_0049DEA8(s32, s32, s32);
extern void func_0049DFB8(s32, s32);
extern void func_0049CFC8(s32, s32);

void func_004BA130(void) {
    s32 index = func_00505B20();
    MenuContext *record = menu_context(index);
    func_004BA598();
    func_004BA330();
    record->mode = 1;
    record->resource = func_0049A9D8((s32)&D_001CDB20, -1);
    func_00506590(func_004A1A60(&D_002218B0__pal, 1), 1);
    func_005071B8(func_004A1A60(&D_002218B0__pal, 1), record->resource);
    func_0049E040(index, 0, D_002218B0__pal);
    func_0049DEA8(index, 0, func_004A1A60(&D_002218B0__pal, 1));
    func_0049DFB8(index, 1);
    func_0049CFC8(index, 0);
}
