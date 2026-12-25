/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 libc_sprintf(s8 *,s8 *,...);
extern void *libc_strncpy(void *,const void *,s32);
extern char D_00197DF8[];
/* Formats and copies a terminated string. */
s32 func_01ED4380(char *out,s32 n)
{
 char buf[64]; libc_sprintf((s8 *)buf,(s8 *)D_00197DF8,2,8,6); libc_strncpy(out,buf,n); out[n-1]=0; return 0;
}
