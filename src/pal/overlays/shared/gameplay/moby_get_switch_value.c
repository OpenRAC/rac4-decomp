#include "pal/l01_0046DD08.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

/* Returns a moby's switch value: the class's own query when it has one, else 1 when flag 4 of
   byte +0xBE is set and 0 otherwise. */
f32 moby_get_switch_value(void *object)
{
    const PalObjectQueryCallbacks *entry;

    if (object == NULL)
        return 0.0f;

    entry = class_vtable_get(*(s16 *)((u8 *)object + 0xBC), 20, 8);
    if (entry != NULL)
        return entry->value(object);

    return (((u8 *)object)[0xBE] & 4) ? 1.0f : 0.0f;
}
