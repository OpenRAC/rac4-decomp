/* cflags: @ee296 @eeas -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_0050DC08. */
typedef struct {
    const u8 *payload;
    s32 payloadLength;
    s32 tag;
    const u8 *input;
    s32 length;
} MenuShortRecord;

s32 func_0040B788__pal(const MenuShortRecord *input, MenuShortRecord *output)
{
    const u8 *data = input->input;
    u32 tag = *data;

    if (tag < 8) {
        if (tag != 0 && (u32)input->length < 2) {
            return 0x801;
        }
        if (input->length == 1) {
            output->payload = NULL;
            output->payloadLength = 0;
            output->tag = 0;
        } else {
            output->payload = data + 1;
            output->payloadLength = input->length - 1;
            output->tag = *input->input;
        }
        return 0;
    }
    return 0x801;
}
