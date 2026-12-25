/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { s32 (*f0)(void); void (*f4)(void); } Drv;
extern Drv *rt_socket_api;
extern s32 rt_socket_users;
extern char rt_pending_dns_query[0x224];
extern char rt_address_discovery[0xC];
extern void func_01EA8968(void);
extern s32 func_01EA8D80();
extern void *libc_memset(void *, s32, s32);
/* Drops one user of the socket services; the last one stops address discovery and the driver and
   clears the state. */
void func_01EA74A0(void) {
    if (rt_socket_users > 0) {
        func_01EA8D80();
        if (--rt_socket_users == 0) {
            rt_socket_api->f4();
            func_01EA8968();
            libc_memset(rt_pending_dns_query, 0, sizeof(rt_pending_dns_query));
            libc_memset(rt_address_discovery, 0, sizeof(rt_address_discovery));
        }
    }
}
