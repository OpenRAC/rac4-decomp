#include "common.h"
#include "names/levels.h"

// Clear bit character of the bit set at +0x140.

typedef struct MpTextField {
    char _p0[0x140];
    u8 allowed_chars[32];
} MpTextField;

/* Removes the character from the accepted set. */
void mp_text_field_forbid_char(MpTextField *field, u8 character) {
    field->allowed_chars[character >> 3] &= ~(1 << (character & 7));
}
