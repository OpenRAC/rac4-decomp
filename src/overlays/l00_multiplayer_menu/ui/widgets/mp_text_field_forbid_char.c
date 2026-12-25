#include "common.h"
#include "names/levels.h"

// Clear bit character of the bit set at +0x140.

typedef struct Type1 {
    char _p0[0x140];
    u8 f140[32];
} Type1;

/* Removes the character from the accepted set. */
void mp_text_field_forbid_char(Type1 *field, u8 character) {
    field->f140[character >> 3] &= ~(1 << (character & 7));
}
