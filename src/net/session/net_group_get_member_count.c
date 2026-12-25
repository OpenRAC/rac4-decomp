/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { char _p0[0x10]; s32 f10; char _p14[4]; } E;
typedef struct { char _p0[0x188]; E *f188; char _p18c[0x4C]; u32 f1D8; } Obj;
/* Writes the number of members of group i to *count. Returns 2 for bad arguments, 3 without a
   group table. */
s32 net_group_get_member_count(Obj *session, u8 group_index, s32 *count) {
    E *groups;
    if (count == 0) {
        return 2;
    }
    *count = 0;
    if (session == 0) {
        return 2;
    }
    if (group_index >= session->f1D8) {
        return 2;
    }
    groups = session->f188;
    if (groups == 0) {
        return 3;
    }
    *count = groups[group_index].f10;
    return 0;
}
