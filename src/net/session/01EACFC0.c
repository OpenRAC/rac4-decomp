/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern void *libc_memcpy(void *,const void *,s32);
extern void func_01EADA78(void *,s32);
/* Copies through a local buffer and transforms it. */
void func_01EACFC0(void *out,const void *in,s32 x)
{
 char buf[0x200]; libc_memcpy(buf,in,0x200); func_01EADA78(buf,x); libc_memcpy(out,buf,0x200);
}
