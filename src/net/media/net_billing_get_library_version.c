/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_sprintf(s8 *,s8 *,...);
extern void *libc_strncpy(void *,const void *,s32);
extern char str_medius_billing_library_version[];
/* Formats and copies a terminated string. */
s32 net_billing_get_library_version(char *out,s32 n)
{
 char buf[64]; libc_sprintf((s8 *)buf,(s8 *)str_medius_billing_library_version,2,8,6); libc_strncpy(out,buf,n); out[n-1]=0; return 0;
}
