/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    char pad0[0x20];
    u8 f20[0x10];
    u32 f30;
} Md2State;

extern void libc_memcpy(void *, void *, u32);
extern void rt_md2_transform(Md2State *, u8 *);

/* Feeds size bytes to an MD2 context: completes the pending 16-byte block, processes whole blocks
   and keeps the rest. */
void rt_md2_update(Md2State *context, u8 *input, u32 size) {
    u32 held;
    u32 needed;
    u32 i;

    held = context->f30;
    needed = 0x10 - held;
    context->f30 = (held + size) & 0xF;
    if (size >= needed) {
        libc_memcpy(&context->f20[held], input, needed);
        rt_md2_transform(context, context->f20);
        for (i = needed; i + 0xF < size; i += 0x10) {
            rt_md2_transform(context, &input[i]);
        }
        held = 0;
    } else {
        i = 0;
    }
    libc_memcpy(&context->f20[held], &input[i], size - i);
}
