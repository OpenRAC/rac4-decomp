/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"

typedef struct { char _p0[4]; s32 f4; } Node;
typedef struct { char _p0[8]; s32 f8; s32 fC; } Grp;
extern Grp *func_01EC8EA8(NetGroupIndexContext *, s32);
extern Node *func_01EC98E8(s32);
s32 func_01EC9FE8(void) {
    NetGroupIndexContext *s = D_001B7258.f138;
    Grp *g;
    s32 i;
    if (s == 0) {
        return -1;
    }
    g = func_01EC8EA8(s, s->f404);
    if (g == 0) {
        return -1;
    }
    for (i = 0; i < g->fC; i++) {
        s32 id = i + g->f8;
        Node *n = func_01EC98E8(id);
        if (n != 0 && n->f4 != 2) {
            return id;
        }
    }
    return -1;
}
