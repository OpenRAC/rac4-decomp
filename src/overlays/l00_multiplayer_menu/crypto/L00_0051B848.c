/* cflags: @ee29 -O2 -G0 */
#include "menu_block_buffer.h"
#include "names/levels.h"

extern void md2_block(MenuBlockBuffer *, u8 *);

/* Pads the partial block and writes the digest. */
void func_L00_0051B848(u8 *out, MenuBlockBuffer *context)
{
    u8 *block = context->partial;
    u32 *state = context->state;
    u32 *checksum = context->checksum;
    s32 pending = context->pending;
    s32 padding = 16 - pending;
    s32 index;

    for (index = pending; index < 16; index++)
        block[index] = padding;
    md2_block(context, block);
    for (index = 0; index < 16; index++)
        block[index] = (u8)checksum[index];
    md2_block(context, block);
    for (index = 0; index < 16; index++)
        out[index] = (u8)state[index];
}
