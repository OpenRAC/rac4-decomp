/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(const char *);
extern s32 utf8_next_char_offset(char *,s32);
extern void *func_0011A41C(void *,const void *,s32);
/* Deletes the UTF-8 character at an offset and returns the offset. */
s32 utf8_delete_char(char *text,s32 offset)
{
 s32 a=libc_strlen(text), b=utf8_next_char_offset(text,offset); func_0011A41C(text+offset,text+b,a-b); text[offset+a-b]=0; return offset;
}
