/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_strncpy(void *, const void *, s32);
extern char net_billing_service_version[];
/* Copies a bounded string and terminates it. */
s32 net_billing_get_service_version(char *p, s32 n)
{
    libc_strncpy(p, net_billing_service_version, n);
    p[n-1]=0;
    return 0;
}
