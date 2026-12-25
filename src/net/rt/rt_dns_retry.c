/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memset(void *, s32, s32);
extern void rt_socket_close(void *arg0);
extern s32 rt_socket_send_to(s32, u64, s32, void *, s32, void *);
extern s32 net_clock_get();
extern void net_clock_elapsed_ms();
extern s32 rt_dns_timeout_response[];

typedef struct {
    u64 v;
} __attribute__((packed)) U64Pk;

/* Resends the pending DNS query every 500 ms; after 60 retries it reports a timeout (0xC358) to
   the callback, closes the socket and clears the query. */
s32 rt_dns_retry(u8 *query) {
    u32 elapsed_ms;
    s32 sent = 0;

    if (*(void **)(query + 0x220) != NULL) {
        net_clock_elapsed_ms(query + 4, &elapsed_ms);
        if (elapsed_ms >= 0x1F5) {
            rt_socket_send_to(*(s32 *)query, ((U64Pk *)(query + 0xC))->v, 0x35, query + 0x14, *(s32 *)(query + 0x214), &sent);
            net_clock_get(query + 4);
            *(s32 *)(query + 0x21C) = *(s32 *)(query + 0x21C) + 1;
        }
        if (*(s32 *)(query + 0x21C) == 0x3C) {
            libc_memset(rt_dns_timeout_response, 0, 0x88);
            rt_dns_timeout_response[33] = 0xC358;
            ((void (*)(void *))*(void **)(query + 0x220))(rt_dns_timeout_response);
            rt_socket_close(*(void **)query);
            libc_memset(query, 0, 0x224);
        }
    }
    return 0;
}
