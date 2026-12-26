/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetSocket { char _p0[0x10]; s32 id; char _p14[0x28]; struct NetSocket *next; } NetSocket;
typedef struct {
    char _p0[4];
    s32 socket_id;
    char _p8[4];
    s32 fC;
    char _p10[4];
    u8 *first_span;
    u8 *second_span;
    s32 first_size;
    s32 second_size;
} ControlReply;

extern NetSocket *net_socket_list[];
extern void libc_memcpy(u8 *dst, u8 *src, s32 n);

/* Copies both spans of a control reply, less the 0x24-byte header, into a stack buffer for the
   matching socket; the copy is not stored anywhere else. Returns 0. */
s32 net_apply_control_reply(ControlReply *reply) {
    NetSocket *socket = net_socket_list[0];
    while (socket != 0) {
        if (socket->id == reply->socket_id) {
            s32 avail = reply->fC;
            s32 want = reply->first_size - 0x24;
            u8 *buf = __builtin_alloca(((u32)(avail + 0xF) >> 4) << 4);
            libc_memcpy(buf, reply->first_span + 0x24, want);
            buf += want;
            if (reply->second_span != 0 && avail - want >= reply->second_size) {
                libc_memcpy(buf, reply->second_span, reply->second_size);
            }
            socket = 0;
        } else {
            socket = socket->next;
        }
    }
    return 0;
}
