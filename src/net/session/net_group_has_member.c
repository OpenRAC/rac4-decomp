/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 *f0; char _p4[0x14]; } E;
typedef struct { char _p0[0x188]; E *f188; char _p18c[0x10]; u16 f19C; char _p19e[0x3A]; u32 f1D8; } Obj;
/* Writes 1 to *is_member when peer j is a member of group i, else 0. Returns 2 for bad arguments, 3
   without a group table. */
s32 net_group_has_member(Obj *session, u8 group_index, u16 peer_index, s32 *is_member) {
    E *groups;
    if (is_member == 0) {
        return 2;
    }
    *is_member = 0;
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
    if (peer_index >= session->f19C) {
        return 2;
    }
    if (groups[group_index].f0[peer_index] != 0) {
        *is_member = 1;
    }
    return 0;
}
