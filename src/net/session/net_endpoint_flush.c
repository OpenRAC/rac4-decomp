/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 {
    u8 b[8];
} Type1;

typedef struct Type2 {
    s32 f0;
    u8 pad4[4];
    Type1 f8;
    s32 f10;
    u8 pad14[0x4A];
    u16 f5E;
    u8 pad60[0x2C];
    struct Type2 *f8C;
} Type2;

typedef struct Type3 {
    s32 f0;
    u8 pad4[8];
    Type2 *f0C;
    u8 pad10[0x34];
    s32 f44;
    u8 pad48[4];
    u8 f4C[8];
    s32 f54;
    u8 pad58[0x18];
    u32 f70;
} Type3;

extern void libc_memset(void *, s32, s32);
extern void func_01EA7538();
extern void rt_socket_send_to(s32 a0, Type1 v, s32 a2, u16 *buf, s32 n, s32 *extra);
extern s32 net_clock_get(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern s32 net_clock_read(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
extern void net_clock_elapsed_ms(void);
extern s32 func_01EBFED0(void *, void *);
extern s32 func_01EC0490(void *);
extern s32 net_endpoint_receive(void *);

/* Sends what every connection has queued, a keepalive on connections silent for over 2000 ms and
   the pending broadcasts, then receives. Returns the first error. */
s32 net_endpoint_flush(Type3 *endpoint) {
    u16 keepalive[8];
    u32 elapsed;
    s32 extra;
    Type2 *connection;
    s32 ret;
    u8 *temp;

    ret = 0xD2F2;
    extra = 0;
    if (endpoint != NULL) {
        connection = endpoint->f0C;
        while (connection != NULL) {
            if (connection->f0 != 0) {
                ret = func_01EBFED0(endpoint, connection);
                if (ret != 0) {
                    return ret;
                }
            }
            if (connection->f0 == 0xD) {
                ((void (*)(void *, void *))net_clock_elapsed_ms)((u8 *)connection + 0x3C, &elapsed);
                if (elapsed < 0x7D1) {
                } else {
                    libc_memset(keepalive, 0, 6);
                    keepalive[0] |= connection->f5E & 0x3FF;
                    rt_socket_send_to(endpoint->f0, connection->f8, connection->f10, keepalive, 6, &extra);
                    ((s32 (*)(void *))net_clock_read)((u8 *)connection + 0x3C);
                }
            }
            connection = connection->f8C;
        }
        if (endpoint->f44 != 0) {
            temp = endpoint->f4C;
            ((void (*)(void *, void *))net_clock_elapsed_ms)(temp, &elapsed);
            if (!(elapsed < endpoint->f70) || endpoint->f54 != 0) {
                ret = func_01EC0490(endpoint);
                if (ret != 0) {
                    return ret;
                }
                ((s32 (*)(void *))net_clock_get)(temp);
                endpoint->f54 = 0;
            }
        }
        func_01EA7538();
        ret = net_endpoint_receive(endpoint);
    }
    return ret;
}
