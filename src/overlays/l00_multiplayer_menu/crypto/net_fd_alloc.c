/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct NetSocket {
    struct NetSocket *next;
    s32 f4;
    s32 id;
    u8 pad[0x48];
    struct NetSocket *child_sockets;
    s32 f58;
    struct NetSocket *f5C;
} NetSocket;

extern NetSocket *net_socket_head[];

// Counts leading ids 0, 1, 2... for which some node (or one of its two sublists) has that id in f8.
s32 net_fd_alloc(void) {
    s32 n = 0;
    NetSocket *p;
    NetSocket *q;

    for (;;) {
        for (p = net_socket_head[0]; p != 0; p = p->next) {
            if (n == p->id) {
                break;
            }
            for (q = p->child_sockets; q != 0; q = q->next) {
                if (n == q->id) {
                    break;
                }
            }
            if (q != 0) {
                break;
            }
            for (q = p->f5C; q != 0; q = q->next) {
                if (n == q->id) {
                    break;
                }
            }
            if (q != 0) {
                break;
            }
        }
        if (p == 0) {
            break;
        }
        n++;
    }
    return n;
}
