#include "common.h"

void *func_005139E0(const u8 *obj, s32 index)
{
    if (index == 0) return *(void *const *)(obj + 0x2EF0);
    if (index == 1) return *(void *const *)(obj + 0x23E4);
    if (index == 2) return *(void *const *)(obj + 0x22F0);
    return NULL;
}
