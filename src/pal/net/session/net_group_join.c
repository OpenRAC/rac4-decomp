/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct {
    void **f0;
    void *f4[3];
    s32 f10;
    s32 f14;
} Type2;
typedef struct { u8 pad0[0x50]; } Type3;
typedef struct {
    u8 pad0[0x184];
    Type3 *f184;
    Type2 *f188;
    u8 f18C;
    u8 pad18D[0xF];
    u16 f19C;
    u8 pad19E[0x3A];
    u32 f1D8;
} Type1;
extern u16 net_make_message_header(s32 arg0, s32 arg1);
extern void func_01EB9880(void *, s32 *, u16 *);
extern s32 net_session_send_to_peers(void *, s32, s32, u16, IovList *);

/* Joins group arg1: empties its member table, enters the local peer and tells the others. While
   the local peer is not yet connected (state not 8 or 9), only remembers the group number for
   later. */
s32 net_group_join(Type1 *session, s32 group_index)
{
    struct { u16 f0; u8 f2; } msg;
    IovList l;
    u16 self;
    s32 state;
    u8 idx;
    u32 i;
    Type2 *group;
    s32 ret;

    idx = group_index;
    self = 0xFFFE;
    state = 0;
    if (session == NULL) {
        return 2;
    }
    if (idx >= session->f1D8) {
        return 2;
    }
    if (session->f188 == NULL) {
        return 3;
    }
    func_01EB9880(session, &state, &self);
    if (self < session->f19C && (state == 8 || state == 9)) {
        group = &session->f188[idx];
        /* Written with goto: the disc's loop has neither a copied first test nor a running pointer. */
        i = 0;
        goto test;
    next:
        group->f0[i] = NULL;
        i++;
    test:
        if (i < session->f19C)
            goto next;
        for (i = 0; i < 3; i++) {
            group->f4[i] = NULL;
        }
        group->f10 = 1;
        group->f0[self] = &session->f184[self];
        msg.f0 = net_make_message_header(6, sizeof(msg));
        msg.f2 = idx;
        l.count = 0;
        l.total = 0;
        l.v[l.count].p = &msg;
        l.v[l.count].n = sizeof(msg);
        l.total += sizeof(msg);
        l.count++;
        ret = net_session_send_to_peers(session, 0, 0, 0xF000, &l);
        if (ret != 0 && ret != 0xD2F3) {
            return ret;
        }
    } else {
        session->f18C = idx;
    }
    return 0;
}
