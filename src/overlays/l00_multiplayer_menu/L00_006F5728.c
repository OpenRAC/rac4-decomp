#include "common.h"

extern const s32 D_L00_004B5EB0[];
extern const char *func_0045E038(s32 id);

/* Resolve the localized display text for the selected index. */
const char *func_L00_006F5728(s32 index)
{
    return func_0045E038(D_L00_004B5EB0[index]);
}
