/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void *func_01EB0D78(void *);
extern void *rt_md2_update(void *,const void *,s32);
extern void rt_md2_final(void *,void *);
/* Computes the MD2 digest of size bytes at a into digest. */
void rt_md2(const void *input,s32 size,void *digest)
{
 s32 context[16]; func_01EB0D78(context); rt_md2_update(context,input,size); rt_md2_final(context,digest);
}
