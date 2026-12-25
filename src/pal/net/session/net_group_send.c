/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u8 pad1C[0x3E - 0x1C]; u16 f3E[4]; u8 pad46[0x50 - 0x46]; } Item_50;
typedef struct { Item_50 **f0; Item_50 *f4[3]; s32 f10; s32 f14; } Group_18;
typedef struct {
    s32 f0;
    u8 pad4[0x184 - 4];
    Item_50 *f184;
    Group_18 *f188;
    u8 pad18C[0x190 - 0x18C];
    Item_50 **f190;
    u8 pad194[0x19C - 0x194];
    u16 f19C;
    u8 pad19E[0x1D8 - 0x19E];
    u32 f1D8;
} Ctx_1DC;
typedef struct { u16 f0; u16 f2; u16 f4; u8 f6; u8 f7; } Msg_8;
extern s32 net_make_message_header(s32 arg0, s32 arg1);
extern void func_01EB9880(void *, s32 *, u16 *);
extern s32 dme_write_le16(u8 *arg0, s32 arg1);
extern s32 dme_write_u8(u8 *arg0, s32 arg1);
extern s32 net_session_send_to_peers(void *c, Item_50 **arg1, u32 n, u16 d, s32 e5);

static inline void iov_push(IovList *l, void *p, s32 n) {
    if (l->count < 8) {
        l->v[l->count].p = p;
        l->v[l->count].n = n;
        l->total += n;
        l->count++;
    }
}

// Builds an 8-byte header for record group_index/sub, pushes it on l and sends it to the group's peers (mode 1) or to every other member (mode 0).
s32 net_group_send(Ctx_1DC *session, u8 group_index, u8 stream, u16 send_flags, u8 priority, IovList *spans) {
    Msg_8 msg;
    u16 local_index;
    s32 local_state;
    Group_18 *group;
    u32 count;
    u32 j;

    local_index = 0xFFFE;
    local_state = 0;
    if (session == NULL) {
        return 2;
    }
    if (group_index >= session->f1D8) {
        return 2;
    }
    if (stream >= 4) {
        return 2;
    }
    if (spans == NULL) {
        return 2;
    }
    func_01EB9880(session, &local_state, &local_index);
    if (local_index >= session->f19C) {
        return 0xD4ED;
    }
    if (session->f188 != NULL) {
        group = &session->f188[group_index];
        dme_write_le16((u8 *)&msg.f0, net_make_message_header(11, (u16)(spans->total + 8)));
        dme_write_le16((u8 *)&msg.f2, session->f184[local_index].f3E[stream]++);
        dme_write_le16((u8 *)&msg.f4, local_index);
        dme_write_u8(&msg.f6, (u8)(group_index | (stream << 6)));
        dme_write_u8(&msg.f7, ((priority & 0xF) << 4) | (send_flags & 0xF));
        iov_push(spans, &msg, 8);
        if (&session->f184[local_index] != group->f0[local_index]) {
            return 0xD4EE;
        }
        if (group->f14 == 1) {
            Item_50 *peers[3];

            count = 0;
            for (j = 0; j < 3; j++) {
                if (group->f4[j] != NULL) {
                    peers[count++] = group->f4[j];
                }
            }
            net_session_send_to_peers(session, peers, count, send_flags, (s32)spans);
            return 0;
        }
        if (group->f14 == 0) {
            count = 0;
            j = 0;
            if (session->f19C != 0) {
                do {
                    if (j != local_index && group->f0[j] != NULL) {
                        session->f190[count++] = group->f0[j];
                    }
                } while (++j < session->f19C);
            }
            net_session_send_to_peers(session, session->f190, count, send_flags, (s32)spans);
        }
    }
    return 0;
}
