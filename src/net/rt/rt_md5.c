/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern void rt_md5_init(s32 *);
extern void *func_01EB1C60(void *,const void *,s32);
extern void rt_md5_final(void *,void *);
/* Computes the MD5 digest of size bytes at a into digest. */
void rt_md5(const void *input,s32 size,void *digest)
{
 s32 context[24]; rt_md5_init(context); func_01EB1C60(context,input,size); rt_md5_final(digest,context);
}
