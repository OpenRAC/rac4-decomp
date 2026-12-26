/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void text_input_tag_construct(void *,s32,s32,s32,s32);
extern void text_input_tag_parse(void *,s32,s32,s32);
extern char password_input_tag_vtable[];
/* Builds a password input tag on top of a text input and reads its settings from the node.
   Returns 1. */
s32 password_input_tag_init(u8 *tag,s32 node,s32 forms,s32 c)
{
 text_input_tag_construct(tag,node,forms,c,1); *(void**)(tag+0xb0)=password_input_tag_vtable; text_input_tag_parse(tag,node,forms,c); *(s32*)(tag+0x2b8)=1; return 1;
}
