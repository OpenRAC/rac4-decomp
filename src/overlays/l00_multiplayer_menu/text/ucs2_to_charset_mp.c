#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00595628). */
extern void charset_setup_mp(void);
extern s32 ucs2_to_charset_char_mp(s16 c);

/* Converts a zero-terminated string of big-endian 16-bit characters to the game character set,
   writing two bytes for codes with bit 15. */
void ucs2_to_charset_mp(void *input, void *output) {
    u8 *src = input;
    u8 *dst = output;
    s32 length = 0;
    s32 c;
    s32 r;

    charset_setup_mp();
    while (src[0] | src[1]) {
        c = (src[0] << 8) | src[1];
        r = ucs2_to_charset_char_mp(c);
        if (r & 0x8000) {
            dst[length++] = r >> 8;
            dst[length++] = r;
        } else {
            dst[length++] = r;
        }
        src += 2;
    }
    dst[length] = 0;
}
