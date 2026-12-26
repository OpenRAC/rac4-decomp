/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *web_copy_string(void *, const void *, s32);
extern void *libc_memset(void *, s32, s32);
extern char str_text_tag[];
/* Initializes a record and embedded buffer. */
void text_tag_set_defaults(u8 *p)
{
 web_copy_string(p+0x38,str_text_tag,0x40); *(s32*)(p+0xb4)=14; *(s32*)(p+0xb8)=0; *(s32*)(p+0xc0)=0; libc_memset(p+0xc4,0,0x80); *(s32*)(p+0x144)=0; *(s32*)(p+0x2c)=-1; *(s32*)(p+0x30)=-256; *(s32*)(p+0xbc)=-1;
}
