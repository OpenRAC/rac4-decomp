#include "pal/category_record.h"

extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 func_00505B20(void);
extern const char *func_004CCB18(void);
extern s32 func_004CDC60(s32);
extern s32 func_004CCFD8(s32);
extern const char *func_0045E850(s32);

const char *func_004CD8A0(s32 a0)
{
    PalCategoryRecord *record = &D_0030EAA0[func_00505B20()];
    s32 id;

    if (a0 == 8) {
        s32 table[6] = {0x32A8, 0x32A9, 0x32AA, 0x32AB, 0x32AC, 0x32AC};
        id = table[record->selection];
        goto done;
    }
    if (a0 == 9) {
        return func_004CCB18();
    }
    if (D_0021EE54 == 0 && D_0021EE58 == 1) {
        goto special;
    }
    if (a0 < 8) {
        id = ((PalCategoryResource *)func_0047D250(func_004CDC60(a0)))->title_id;
        goto done;
    }
    id = ((PalCategoryDescriptor *)func_00548D28(func_004CDC60(a0), 0))->title_id;
    goto done;

special:
    id = ((PalCategoryDescriptor *)func_00548D28(func_004CCFD8(a0), 0))->title_id;
done:
    return func_0045E850(id);
}
