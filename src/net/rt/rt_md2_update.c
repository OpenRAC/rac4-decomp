/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    char pad0[0x20];
    u8 block[0x10];
    u32 held;
} Md2Context;

extern void libc_memcpy(void *, void *, u32);
extern void rt_md2_transform(Md2Context *, u8 *);

/* Feeds size bytes to an MD2 context: completes the pending 16-byte block, processes whole blocks
   and keeps the rest. */
void rt_md2_update(Md2Context *context, u8 *input, u32 size) {
    u32 held;
    u32 needed;
    u32 i;

    held = context->held;
    needed = 0x10 - held;
    context->held = (held + size) & 0xF;
    if (size >= needed) {
        libc_memcpy(&context->block[held], input, needed);
        rt_md2_transform(context, context->block);
        for (i = needed; i + 0xF < size; i += 0x10) {
            rt_md2_transform(context, &input[i]);
        }
        held = 0;
    } else {
        i = 0;
    }
    libc_memcpy(&context->block[held], &input[i], size - i);
}
