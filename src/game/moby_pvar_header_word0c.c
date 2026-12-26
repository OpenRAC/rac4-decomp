#include "pal/object_data.h"
#include "names/game.h"

/* As `moby_get_linked_moby_vars`, for word 0xC of the data block. */
s32 moby_pvar_header_word0c(PalObject *object) {
    if (object == NULL) {
        return 0;
    }
    if (object->data == NULL) {
        return 0;
    }
    if (object->flags & 0x20) {
        return (s32)object->data[3];
    }
    return 0;
}
