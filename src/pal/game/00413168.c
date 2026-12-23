/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 *data;
    u32 length;
} Bytes;

extern s32 func_003FE928(void *, Bytes *, u8 *, u32);

s32 func_00413168__pal(u8 *output, u8 *input, u32 base, u32 *offsets, u32 count, void *object)
{
    u32 i;
    Bytes value;
    Bytes *out;
    s32 result;

    for (i = 0; i < count; i++) {
        out = (Bytes *)(output + (offsets[i] - base));
        value = *(Bytes *)(input + (offsets[i] - base));
        while (value.length != 0 && *value.data == 0) {
            value.length--;
            value.data++;
        }
        out->length = value.length;
        result = func_003FE928(object, out, value.data, value.length);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
