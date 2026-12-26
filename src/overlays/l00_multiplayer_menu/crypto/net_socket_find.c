#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct SocketNode {
    struct SocketNode *next;
    u8 pad4[4];
    s32 id;
} SocketNode;
extern SocketNode *net_socket_head[];

/* from rac3-decomp's func_L39_0066E338 */
SocketNode *net_socket_find(s32 id) {
    SocketNode *p = net_socket_head[0];
    while (p != 0) {
        if (id == p->id) {
            return p;
        }
        p = p->next;
    }
    return 0;
}
