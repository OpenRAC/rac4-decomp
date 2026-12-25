/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

/* Translates encoder errors 0x800 to 0x804 into big number library errors; other codes pass
   through. */
s32 codec_error_to_crypto_error(s32 code)
{
    switch (code) {
    case 0x800:
        return 6;
    case 0x801:
        return 5;
    case 0x802:
        return 0xA;
    case 0x803:
        return 0x10;
    case 0x804:
        return 2;
    }
    return code;
}
