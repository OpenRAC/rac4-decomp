#include "common.h"
#include "names/levels.h"

// Set bit character of the bit set at +0x140.

typedef struct Type1 {
    char _p0[0x140];
    u8 f140[32];
} Type1;

/* Adds the character to the set of characters the field accepts. */
void mp_text_field_allow_char(Type1 *field, u8 character) {
    field->f140[character >> 3] |= 1 << (character & 7);
}
