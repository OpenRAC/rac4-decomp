/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *web_copy_string(void *, const void *, s32);
extern char str_logout_tag[];
/* Initializes a record. */
s32 logout_tag_set_defaults(void *record)
{
 u8 *p=record;
 void *result = web_copy_string(p+0x38,str_logout_tag,0x40); *(s32*)(p+8)=0; return (s32)result;
}
