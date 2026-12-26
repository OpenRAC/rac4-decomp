#include "pal/object_data.h"
#include "names/game.h"

/* Read data word 0x08 only for a valid object, data pointer and flag 0x20. */
u32 moby_pvar_header_word08(PalObject *object)
{
    u32 *data;
    if (object != NULL)
        goto present;
empty:
    return 0;
present:
    if (!(object->flags & 0x20))
        goto empty;
    data = object->data;
    if (data == NULL)
        goto empty;
    return data[2];
}
