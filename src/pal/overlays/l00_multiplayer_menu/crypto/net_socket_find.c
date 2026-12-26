#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct S_567180 { struct S_567180 *next; s32 f4; s32 id; } S_567180;
extern S_567180 *net_socket_head[];

/* PAL: from rac3-decomp's func_L39_0066E338 */
S_567180 *net_socket_find(s32 id) {
    S_567180 *p = net_socket_head[0];
    while (p != 0) {
        if (id == p->id) {
            return p;
        }
        p = p->next;
    }
    return 0;
}
