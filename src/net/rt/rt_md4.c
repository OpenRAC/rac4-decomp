/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void rt_md4_init(void *);
extern void *func_01EB10E0(void *,const void *,s32);
extern void rt_md4_final(void *,void *);
/* Computes the MD4 digest of size bytes at a into digest. */
void rt_md4(const void *input,s32 size,void *digest)
{
 s32 context[24]; rt_md4_init(context); func_01EB10E0(context,input,size); rt_md4_final(context,digest);
}
