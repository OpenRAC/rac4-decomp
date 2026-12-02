#include "pal/category_record.h"

extern s32 func_00505B20(void);
extern s32 func_004CC978(void);
extern s32 func_004CDC60(s32), func_004CCFD8(s32);
extern s32 D_0021EE54, D_0021EE58;

s32 func_004CD748(s32 selection)
{
    PalCategoryRequest request;
    PalCategoryRecord *state = (PalCategoryRecord *)((u32)D_0030EAA0 + (u32)func_00505B20() * 0x64);
    if (selection == 8) {
        request.type = 5;
        request.selection = state->selection;
        func_00498C98(&request);
        return request.value;
    }
    if (selection == 9)
        return func_004CC978();
    if ((D_0021EE54 || D_0021EE58 != 1) && selection < 8)
        return ((PalCategoryResource *)func_0047D250(func_004CDC60(selection)))->text;
    return ((PalCategoryDescriptor *)func_00548D28(func_004CCFD8(selection), 0))->text;
}
