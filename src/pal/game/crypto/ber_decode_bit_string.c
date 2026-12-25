/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/game.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_0050DC08. */
typedef struct {
    const u8 *payload;
    s32 payloadLength;
    s32 tag;
    const u8 *input;
    s32 length;
} MenuShortRecord;

/* Decodes a bit string: stores the data after the first byte, its length and the unused bit
   count in output. Returns 0x801 for a bad count or a missing byte. */
s32 ber_decode_bit_string(const MenuShortRecord *input, MenuShortRecord *output)
{
    const u8 *bytes = input->input;
    u32 unused_bits = *bytes;

    if (unused_bits < 8) {
        if (unused_bits != 0 && (u32)input->length < 2) {
            return 0x801;
        }
        if (input->length == 1) {
            output->payload = NULL;
            output->payloadLength = 0;
            output->tag = 0;
        } else {
            output->payload = bytes + 1;
            output->payloadLength = input->length - 1;
            output->tag = *input->input;
        }
        return 0;
    }
    return 0x801;
}
