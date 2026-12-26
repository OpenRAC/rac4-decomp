#include "common.h"
#include "names/levels.h"

// Set bit character of the bit set at +0x140.

typedef struct MpTextField {
    char _p0[0x140];
    u8 allowed_chars[32];
} MpTextField;

/* Adds the character to the set of characters the field accepts. */
void mp_text_field_allow_char(MpTextField *field, u8 character) {
    field->allowed_chars[character >> 3] |= 1 << (character & 7);
}
