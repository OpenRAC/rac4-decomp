/* cflags: @ee296 -O2 -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *web_copy_string(void *,const void *,s32);
extern void *libc_memset(void *,s32,s32);
extern char str_static_image_tag[],str_not_set_2[];
/* Initializes a record and its embedded buffers. */
void static_image_tag_set_defaults(u8 *p)
{
 web_copy_string(p+0x38,str_static_image_tag,0x40); libc_memset(p+0xb4,0,0x80); *(s32*)(p+0x30)=-1; *(u32*)(p+0x2c)=0xff000000; *(s32*)(p+0x16c)=-1; *(s32*)(p+0x15c)=0; *(s32*)(p+0x160)=0; web_copy_string(p+0x134,str_not_set_2,0x20);
}
