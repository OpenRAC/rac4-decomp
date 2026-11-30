/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

typedef struct MenuRecord MenuRecord;

extern s32 func_L00_00501230(s32);
extern s32 func_L00_0051D360(MenuRecord *);
extern void func_L00_0051D500(s32 object);

// Checks whether a record needs an update while the feature is enabled.
s32 func_L00_00508318(MenuRecord *record) {
    if (func_L00_00501230(2)) {
        return func_L00_0051D360(record);
    }
    return 0;
}

void func_L00_005083A8(s32 object)
{
    func_L00_0051D500(object);
}
