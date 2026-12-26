/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
/* Clears the embedded record and fields. */
void list_box_tag_clear_items(u8 *p)
{
    libc_memset(p + 0xc0, 0, 0x190);
    *(s32 *)(p+0x250)=0;
    *(s32 *)(p+0x254)=0;
    *(s32 *)(p+0x258)=0;
    *(s32 *)(p+0x25c)=0;
    *(s32 *)(p+0x260)=0;
    *(s32 *)(p+0x264)=0;
}
