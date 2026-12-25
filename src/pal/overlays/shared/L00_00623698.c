#include "common.h"

extern const s32 D_L00_004B2568[];
extern const char *func_0045E850(s32 id);

/* Resolve the localized display text for the selected index. */
const char *func_L00_00623698(s32 index)
{
    return func_0045E850(D_L00_004B2568[index]);
}
