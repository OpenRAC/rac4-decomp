/* cflags: @ee29 -O2 -G0 */
#include "menu_block_buffer.h"

extern void func_L00_0051B620(MenuBlockBuffer *, u8 *);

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
    func_L00_0051B620(context, block);
    for (index = 0; index < 16; index++)
        block[index] = (u8)checksum[index];
    func_L00_0051B620(context, block);
    for (index = 0; index < 16; index++)
        out[index] = (u8)state[index];
}
