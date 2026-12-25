#include "common.h"
#include "names/game.h"
typedef struct {
    u8 *data;
    u32 remaining;
} Cursor;
typedef struct {
    u8 prefix[12];
    Cursor cursor;
} Input;
/* Copies the input cursor to output and skips leading zero bytes. Returns 0x801 for an empty or
   negative integer. */
s32 ber_decode_unsigned_integer(const Input *input, Cursor *output)
{
    u32 remaining;
    u8 *next_data;
    *output = input->cursor;
    remaining = output->remaining;
    if (!remaining || (output->data[0] & 0x80))
        return 0x801;
    goto test;
next:
    {
        u32 nextRemaining = remaining - 1;
        output->data = next_data;
        output->remaining = nextRemaining;
        remaining = nextRemaining;
    }
test:
    if (remaining) {
        u8 *data = output->data;
        next_data = data + 1;
        if (!*data)
            goto next;
    }
    return 0;
}
