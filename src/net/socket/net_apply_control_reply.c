/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[0x10]; s32 f10; char _p14[0x28]; struct Node *f3C; } Node;
typedef struct {
    char _p0[4];
    s32 f4;
    char _p8[4];
    s32 fC;
    char _p10[4];
    u8 *f14;
    u8 *f18;
    s32 f1C;
    s32 f20;
} Obj;

extern Node *net_socket_list[];
extern void libc_memcpy(u8 *dst, u8 *src, s32 n);

/* Copies both spans of a control reply, less the 0x24-byte header, into a stack buffer for the
   matching socket; the copy is not stored anywhere else. Returns 0. */
s32 net_apply_control_reply(Obj *reply) {
    Node *socket = net_socket_list[0];
    while (socket != 0) {
        if (socket->f10 == reply->f4) {
            s32 avail = reply->fC;
            s32 want = reply->f1C - 0x24;
            u8 *buf = __builtin_alloca(((u32)(avail + 0xF) >> 4) << 4);
            libc_memcpy(buf, reply->f14 + 0x24, want);
            buf += want;
            if (reply->f18 != 0 && avail - want >= reply->f20) {
                libc_memcpy(buf, reply->f18, reply->f20);
            }
            socket = 0;
        } else {
            socket = socket->f3C;
        }
    }
    return 0;
}
