/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern u8 D_00170508[];
extern u8 D_0016FF60[];
extern void text_area_tag_free_buffers(void *);
extern void func_01EF3748(void *);

/* Destroys a text area tag: frees its buffers, restores the base vtable and frees the object
   when bit 0 of the flag is set. */
void func_01EF97DC(u8 *tag, s32 flags)
{
    *(u32 *)(tag + 0xB0) = (u32)D_00170508;
    text_area_tag_free_buffers(tag);
    *(u32 *)(tag + 0xB0) = (u32)D_0016FF60;
    if (flags & 1) {
        func_01EF3748(tag);
    }
}
