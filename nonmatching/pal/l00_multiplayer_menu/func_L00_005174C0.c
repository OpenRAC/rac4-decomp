/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. BYTES 17/196. The buffer pointer and requested length occupy $s0 and $s1 in the reverse order. The old catalogue split the prologue at 0x005174D8.
 * Compare with: python tools/check_func.py --version pal func_L00_005174C0 nonmatching/pal/l00_multiplayer_menu/func_L00_005174C0.c --diff
 */
#include "pal/l00_hash_table.h"

typedef struct {
    s32 length;
    u8 *data;
    s32 capacity;
} PalMenuGrowBuffer;

extern void *func_0011A518(void *, s32, u32);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

s32 func_L00_005174C0(PalMenuGrowBuffer *buffer, s32 length)
{
    s32 oldLength = buffer->length;
    if (oldLength < length) {
        s32 capacity = buffer->capacity;
        if (capacity >= length) {
            func_0011A518(buffer->data + oldLength, 0, length - oldLength);
        } else {
            s32 newCapacity = length + 0x10;
            u8 *data;
            if (buffer->data == NULL) {
                data = func_L00_004FB1D8(newCapacity);
            } else {
                data = func_L00_004FB200(buffer->data, newCapacity, capacity);
            }
            if (data == NULL) {
                func_L00_004F89C8(7, 0x64, 0x21, NULL, 0);
                length = 0;
                goto done;
            }
            buffer->capacity = newCapacity;
            buffer->data = data;
        }
    }
    buffer->length = length;
done:
    return length;
}
