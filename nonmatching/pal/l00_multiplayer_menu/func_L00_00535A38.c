/* cflags: @ee29 -O2 -G0 */
/* PAL draft. SIZE ours 140 / disc 148. The decoder validates the integer type and length and assembles the bytes in order. The loop and returned value use different registers.
 * Compare with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00535A38
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00535A38.c --diff. */
/* The current stock PAL catalogue comparison reports SIZE ours 140 / disc 152. */
#include "pal/l00_hash_table.h"

typedef struct {
    u32 length;
    s32 type;
    u8 *data;
} PalMenuEncodedInteger;

s64 func_L00_00535A38(const PalMenuEncodedInteger *integer)
{
    u32 index;
    u32 length;
    u32 negative = 0;
    u64 result = 0;
    const u8 *bytes;

    if (integer == NULL) {
        return 0;
    }
    if (integer->type == 0x102) {
        negative = 1;
    } else if (integer->type != 2) {
        return 0;
    }
    length = integer->length;
    if (length > 8) {
        return 0xFFFFFFFFU;
    }
    bytes = integer->data;
    if (bytes == NULL) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        result = (result << 8) | bytes[index];
    }
    return negative ? (s64)(-result) : (s64)result;
}
