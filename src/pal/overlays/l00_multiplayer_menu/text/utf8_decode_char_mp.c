#include "pal/decode_character.h"
#include "names/pal/levels.h"

s16 utf8_decode_char_mp(u8 *s, s32 *pos)
{
    return decode_character(s, pos);
}
