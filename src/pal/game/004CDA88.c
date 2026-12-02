#include "pal/category_record.h"

s32 D_0021EE54 = 0;
extern s32 D_0021EE58;
extern s32 func_00505B20(void);
extern const char *func_004CCCD0(void);
extern s32 func_004CDC60(s32);
extern s32 func_004CCFD8(s32);
extern const char *func_0045E850(s32);
const char *func_004CDA88(s32 index)
{
    PalCategoryRequest event;
    PalCategoryRecord *state = (PalCategoryRecord *)((u32)D_0030EAA0 + (u32)func_00505B20() * 0x64);
    s32 text;
    s32 selection;
    if (index == 8) {
        event.type = 5;
        event.selection = state->selection;
        func_00498C98(&event);
        text = event.description;
        goto display;
    }
    if (index == 9)
        return func_004CCCD0();
    if (D_0021EE54 != 0 || D_0021EE58 != 1) {
        if (index < 8) {
            text = ((PalCategoryResource *)func_0047D250(func_004CDC60(index)))->text_id;
            goto display;
        }
        selection = func_004CDC60(index);
    } else
        selection = func_004CCFD8(index);
    text = ((PalCategoryDescriptor *)func_00548D28(selection, 0))->text_id;
display:
    return func_0045E850(text);
}
