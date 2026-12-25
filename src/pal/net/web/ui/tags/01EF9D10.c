/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    s16 start;
    s16 end;
    s16 index;
    s16 pad;
    s32 value;
} Line;

typedef struct {
    u8 pad00[0xB4];
    void *data;
    s32 length;
    s32 capacity;
    u8 padC0[0x58];
    Line *lines;
    u8 pad11C[0x10];
    s32 defaultValue;
} Buffer;

extern void libc_memset(void *, s32, s32);
extern void func_01EF9E18(Buffer *);
extern char D_0019D240[];

/* Clear the text buffer and reset its line records. */
void func_01EF9D10__pal(Buffer *buffer)
{
    s32 i;

    libc_memset(buffer->data, 0, buffer->length);
    if (!buffer->lines) {
        assert_fail(D_0019D240, 0x1D2);
    }
    for (i = 0; i < buffer->capacity + 1; i++) {
        if (i == 0) {
            buffer->lines[0].start = 0;
        } else {
            buffer->lines[i].start = -1;
        }
        buffer->lines[i].value = buffer->defaultValue;
        buffer->lines[i].index = i;
        buffer->lines[i].end = 0;
    }
    func_01EF9E18(buffer);
}
