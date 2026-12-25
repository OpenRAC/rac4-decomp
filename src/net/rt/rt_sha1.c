/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void func_01EAE980(void *);
extern void *func_01EAEA48(void *,const void *,s32);
extern void rt_sha1_final(void *,void *,s32);
/* Computes the SHA-1 digest of size bytes at a and writes output_size bytes of it to output. */
void rt_sha1(const void *input,s32 size,void *output,s32 output_size)
{
 s32 context[24]; func_01EAE980(context); func_01EAEA48(context,input,size); rt_sha1_final(context,output,output_size);
}
