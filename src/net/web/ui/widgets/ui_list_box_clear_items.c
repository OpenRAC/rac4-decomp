/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *,s32,s32);
/* Clears the optional buffer and counters. */
void ui_list_box_clear_items(u8 *p)
{
 void *q=*(void**)(p+0xc0); if(q) libc_memset(q,0,*(s32*)(p+0xc4)*4); *(s32*)(p+0xcc)=0; *(s32*)(p+0xd0)=0; *(s32*)(p+0xd4)=0;
}
