#include "common.h"
#include "names/levels.h"

/* Returns the letter for the message type byte at the pointer (type plus A). */
s32 mp_message_type_letter(u8 *type) {
    return (*type + 0x41) & 0xFF;
}
