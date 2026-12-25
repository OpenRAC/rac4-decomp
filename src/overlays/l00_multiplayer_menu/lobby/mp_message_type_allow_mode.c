#include "common.h"
#include "names/levels.h"
s32 mp_message_type_get();                            /* extern */

/* Allows the message type to be received in the given mode (0 or 1). */
void mp_message_type_allow_mode(s32 type_index, s32 mode) {
    s32 entry;

    entry = mp_message_type_get();
    if ((entry != 0) && (mode < 2)) {
        (*(s8 *)((u8 *)((entry + mode)) + 4)) = 1;
    }
}
