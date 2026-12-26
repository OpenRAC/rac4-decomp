/* cflags: @ee296 -O2 -G0 */
#include "net_reply.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 a;
    s32 b;
} Pair;

typedef struct {
    u8 pad[0x5E];
    u16 flags : 10;
    u16 lo : 6;
} Src;

extern void *libc_memset(char *p, s32 fill, s32 n);
extern void rt_socket_send_to(s32 a0, Pair v, s32 a2, u16 *buf, s32 n, s32 *extra);

/* Build the six-word request from the source block and hand it to the writer. */
s32 net_conn_send_reset(s32 *a, char *b)
{
    u16 buf[8];
    s32 extra = 0;

    libc_memset((char *)buf, 0, 6);
    buf[0] = ((Src *)b)->flags | 0x1000;
    rt_socket_send_to(a[0], *(Pair *)(b + 8), *(s32 *)(b + 0x10), buf, 6, &extra);
    return 0;
}
