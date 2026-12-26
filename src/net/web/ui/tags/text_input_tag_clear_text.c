/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memset(void *, s32, s32);
/* Clears two buffers and counters. */
void text_input_tag_clear_text(u8 *p)
{
  libc_memset(p+0xb8,0,0x200); libc_memset(p+0x2e4,0,0x200); *(s32*)(p+0x2c0)=0; *(s32*)(p+0x2dc)=0; *(s32*)(p+0x2e0)=0;
}
