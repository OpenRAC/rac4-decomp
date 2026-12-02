#include "pal/l01_0046DD08.h"

f32 func_L01_00570B30(void *object)
{
    const PalObjectQueryCallbacks *entry;

    if (object == NULL)
        return 0.0f;

    entry = func_0046DD08(*(s16 *)((u8 *)object + 0xBC), 20, 8);
    if (entry != NULL)
        return entry->value(object);

    return (((u8 *)object)[0xBE] & 4) ? 1.0f : 0.0f;
}
