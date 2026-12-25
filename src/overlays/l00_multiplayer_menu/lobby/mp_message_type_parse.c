#include "common.h"
#include "names/levels.h"

// Parse one letter 'A'..'[' at text: store its index in *out_type and the next position in *out_rest.

/* Reads one type letter from A to [ at the start of a message, storing its index and the
   position after it. Returns 1 if the letter is valid. */
s32 mp_message_type_parse(u8 *text, s32 *out_type, u8 **out_rest) {
    s32 valid = 0;

    if (text[0] >= 'A' && text[0] <= 'Z' + 1) {
        if (out_type != 0) {
            *out_type = text[0] - 'A';
        }
        if (out_rest != 0) {
            *out_rest = text + 1;
        }
        valid = 1;
    }
    return valid;
}
