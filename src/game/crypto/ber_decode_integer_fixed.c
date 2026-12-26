/* cflags: @ee296 -O2 -G8 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/crypto/ber_decode_integer_fixed.c, with the US names. */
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

typedef struct {
    u8 *buf;
    s32 len;
} Req;

extern s32 ber_decode_unsigned_integer(const Input *, Cursor *);
extern void mem_set_checked(void *, s32, u32);
extern void mem_copy_checked(void *, const void *, u32);

/* Decodes an unsigned integer into a fixed-size buffer, right aligned with leading zeros.
   Returns 0x801 when it does not fit. */
s32 ber_decode_integer_fixed(const Input *input, Req *request)
{
    Cursor cursor;
    s32 result = ber_decode_unsigned_integer(input, &cursor);
    u32 remaining;
    u32 length;
    u32 padding;

    if (result != 0)
        return result;
    remaining = cursor.remaining;
    result = 0x801;
    length = (u32)request->len;
    if (length < remaining)
        return result;
    padding = length - remaining;
    mem_set_checked(request->buf, 0, padding);
    mem_copy_checked(request->buf + padding, cursor.data, cursor.remaining);
    return 0;
}
