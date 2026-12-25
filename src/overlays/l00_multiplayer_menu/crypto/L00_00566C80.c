#include "common.h"
#include "names/level_00.h"

typedef struct Node_566C80 {
    struct Node_566C80 *next;
    u8 pad4[4];
    s32 id;
} Node_566C80;
extern Node_566C80 *net_socket_head[];

/* from rac3-decomp's func_L39_0066E338 */
Node_566C80 *func_L00_00566C80(s32 id) {
    Node_566C80 *p = net_socket_head[0];
    while (p != 0) {
        if (id == p->id) {
            return p;
        }
        p = p->next;
    }
    return 0;
}
