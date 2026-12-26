/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *web_copy_string(void *,const void *,s32);
extern char str_ticker_tag[],str_tag_class_not_set[];
/* Initializes a network record. */
void ticker_tag_set_defaults(u8 *p)
{
 web_copy_string(p+0x38,str_ticker_tag,0x40); *(s32*)(p+0xb4)=14; *(s32*)(p+0x30)=-256; *(s32*)(p+0x2c)=-1; *(void**)(p+0xa0)=str_tag_class_not_set; *(s32*)(p+0xb8)=0; *(s32*)(p+0xbc)=0; *(s32*)(p+0x10)=0; *(s32*)(p+0xc0)=0;
}
