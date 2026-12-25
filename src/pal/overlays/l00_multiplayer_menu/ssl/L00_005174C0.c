/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/l00_hash_table.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    s32 length;
    u8 *data;
    s32 capacity;
} PalMenuGrowBuffer;

extern void *libc_memset(void *, s32, u32);
extern s32 ERR_put_error(s32, s32, s32, s32, s32);

s32 func_L00_005174C0(void *object, s32 length)
{
    PalMenuGrowBuffer *buffer = object;
    s32 oldLength = buffer->length;
    s32 newCapacity;
    u8 *data;

    if (length <= oldLength) {
        buffer->length = length;
        return length;
    }
    if (length <= buffer->capacity) {
        libc_memset(buffer->data + oldLength, 0, length - oldLength);
        buffer->length = length;
        return length;
    }

    newCapacity = length + 0x10;
    if (buffer->data == NULL) {
        data = func_L00_004FB1D8(newCapacity);
    } else {
        data = func_L00_004FB200(buffer->data, newCapacity, buffer->capacity);
    }
    if (data == NULL) {
        ERR_put_error(7, 0x64, 0x21, 0, 0);
        length = 0;
    } else {
        buffer->capacity = newCapacity;
        buffer->data = data;
        buffer->length = length;
    }
    return length;
}
