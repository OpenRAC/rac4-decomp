/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void *libc_memcpy(void *,const void *,s32);
extern void rt_integer_modulo(void *,s32);
/* Copies through a local buffer and transforms it. */
void rt_integer_modulo_copy(void *out,const void *in,s32 x)
{
 char buf[0x200]; libc_memcpy(buf,in,0x200); rt_integer_modulo(buf,x); libc_memcpy(out,buf,0x200);
}
