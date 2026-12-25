/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Packs a dotted IPv4 address text into a word with the first octet in the low byte, ignoring
   characters that are not digits or dots. Null gives 0. */
u32 dme_pack_ipv4(s8 *text) {
    s32 digit;
    s32 top_byte;
    s32 octet;
    s8 *cursor;
    s8 character;
    u32 packed;

    packed = 0;
    octet = 0;
    if (text != NULL) {
        character = *text;
        cursor = text + 1;
        if (character != 0) {
            do {
                digit = character - 0x30;
                if (character == 0x2E) {
                    top_byte = octet << 0x18;
                    packed = (packed >> 8) + top_byte;
                    octet = 0;
                } else if ((u32)(digit & 0xFF) < 0xA) {
                    octet = octet * 2;
                    octet = octet + (octet << 2);
                    octet = octet + digit;
                }
                character = *cursor;
                cursor += 1;
            } while (character != 0);
        }
        packed = (packed >> 8) + (octet << 0x18);
    }
    return packed;
}
