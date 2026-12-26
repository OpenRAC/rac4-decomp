#include "pal/decode_character.h"
#include "names/pal/game.h"

s16 utf8_decode_next(u8 *s, s32 *pos)
{
    return decode_character(s, pos);
}
