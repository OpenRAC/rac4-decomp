/* cflags: @ee296 -O2 -G0 */
#include "net_reply.h"
#include "names/net.h"

extern void func_01EB9880(void *, s32 *, u16 *);
extern s32 func_01EB9918(char *p);
extern void func_01EBB8E0(void *, void *);
extern s32 func_01EBCF88(void *o, void *a1);
extern void net_session_clear_peer(void *arg0, void *arg1);
extern s32 func_01EBDDE8(s32 o, void *c, s32 which, u32 a3);
extern s32 func_01EBDEF0(void *arg0, u16 *arg1);
extern void net_connection_set_user_data(s32 *a0, s32 a1);
extern void net_connection_accept(s32, void *);

typedef struct {
    s32 f0;
    char pad4[0x180];
    char *f184;
    char pad188[0x40];
    s32 f1C8;
    char pad1CC[4];
    u32 f1D0;
    u32 f1D4;
} Type1;

typedef struct {
    s32 f0;
    void *f4;
    char pad8[0x1C];
    u16 f24[8];
    s16 f34;
    char pad36[0x1A];
} Type2;

/* Handles an incoming link. A host that accepts joins gives it a free peer slot and accepts it,
   or rejects it when full; otherwise the link is held in the pending table. */
/* Handles a message by registering the sender in the object's table of 0x50-byte entries. */
void net_session_on_link_incoming(Type1 *session, void *link)
{
    s32 local_state = 0;
    s32 peer_index = 0xFFFE;
    u16 local_index = peer_index;
    Type2 *peer;

    func_01EB9880(session, &local_state, &local_index);
    if (local_state == 9) {
        if (session->f1C8 == 0) {
            func_01EBB8E0(session, link);
            return;
        }
        peer_index = func_01EB9918((char *)session);
        if (peer_index != 0xFFFE) {
            peer = (Type2 *)(session->f184 + peer_index * 0x50);
            net_session_clear_peer(session, peer);
            peer->f4 = link;
            peer->f0 = 2;
            func_01EBDEF0(link, peer->f24);
            peer->f34 = 0;
            func_01EBCF88(session, link);
            net_connection_set_user_data((s32 *)link, peer_index);
            net_connection_accept(session->f0, link);
            func_01EBDDE8(session->f0, link, 0, session->f1D0);
            func_01EBDDE8(session->f0, link, 1, session->f1D4);
            return;
        }
        func_01EBF100((s32 *)session->f0, link);
        return;
    }
    func_01EBB8E0(session, link);
}
