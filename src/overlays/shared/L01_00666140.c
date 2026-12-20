#include "common.h"

/* Return zero if the object or its data is absent. */
s32 func_L01_00666140(void *object)
{
    u8 *data;

    if (object == NULL || (data = *(u8 **)((u8 *)object + 0xAC)) == NULL)
        return 0;
    return *(s32 *)(data + 0xE0);
}
