/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x24];
    u16 f24;
    u8 pad26[0xE];
    u16 f34;
    u8 pad36[0x1A];
} Type1;

typedef struct {
    u8 pad0[0x184];
    Type1 *f184;
    u8 pad188[0x5C];
    u32 f1E4 : 8;
} Type2;

typedef struct {
    u16 f0;
    u8 pad2[2];
    u8 f4[8];
    u8 fC[8];
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1A;
    u16 f1C;
    u16 f1E;
    u8 pad20[2];
    u8 f22;
    u8 pad23;
} Type3;

extern void func_01EB9880(void *, s32 *, u16 *);
extern void *libc_memset(void *, s32, u32);
extern u16 net_make_message_header(s32, s32);
extern s32 func_01EB7220(Type2 *, s32, void *, void *);
extern s32 func_01EB7160(Type2 *, s32, s32, void *, void *);

/* Fills in a peer's description: its number, the last active peer, its ports and its two addresses. */
s32 net_session_make_peer_info(Type2 *session, u16 peer_index, Type3 *info) {
    u8 first_address[16];
    u8 second_address[16];
    u16 local_index = 0xFFFE;
    s32 local_state = 0;
    s32 first_port;
    s32 second_port;
    s32 result;
    Type1 *peer;
    u8 value;

    func_01EB9880(session, &local_state, &local_index);
    libc_memset(info, 0, sizeof(Type3));
    info->f0 = net_make_message_header(0, sizeof(Type3));
    info->f18 = peer_index;
    info->f1A = local_index;
    peer = (Type1 *)(peer_index * sizeof(Type1) + (u32)session->f184);
    value = session->f1E4;
    info->f1C = peer->f34;
    info->f1E = peer->f24;
    info->f22 = value;
    if (peer_index == local_index) {
        result = func_01EB7220(session, 0, first_address, &first_port);
        if (result != 0) {
            return result;
        }
        result = func_01EB7220(session, 1, second_address, &second_port);
        if (result != 0) {
            return result;
        }
    } else {
        result = func_01EB7160(session, peer_index, 0, first_address, &first_port);
        if (result != 0) {
            return result;
        }
        result = func_01EB7160(session, peer_index, 1, second_address, &second_port);
        if (result != 0) {
            return result;
        }
    }
    __builtin_memcpy(info->f4, first_address, 8);
    __builtin_memcpy(info->fC, second_address, 8);
    info->f14 = first_port;
    info->f16 = second_port;
    return result;
}
