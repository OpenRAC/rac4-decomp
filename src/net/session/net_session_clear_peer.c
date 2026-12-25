/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0x19C];
    u16 f19C;
};
struct Type2 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s16 f24;
    char _p26[0x2];
    char f28[0x8];
    s32 f30;
    s16 f34;
    char f36[0x8];
    char f3E[0x8];
    char _p46[0x2];
    s32 f48;
    void *f4C;
};

void libc_memset(void *, s32, s32);
void func_01EA8B78(void *);

/* Resets every field of a peer record and its pending bit set. */
void net_session_clear_peer(Type1 *session, Type2 *peer) {
    if (peer != NULL) {
        peer->f0 = 0;
        peer->f4 = 0;
        peer->f8 = 0;
        peer->fC = 0;
        peer->f10 = 0;
        peer->f14 = 0;
        peer->f18 = 0;
        peer->f1C = 0;
        peer->f20 = 0;
        peer->f24 = 0;
        func_01EA8B78(peer->f28);
        peer->f30 = 0;
        peer->f34 = 0;
        libc_memset(peer->f36, 0, 8);
        libc_memset(peer->f3E, 0, 8);
        peer->f48 = 0;
        libc_memset(peer->f4C, 0, ((u32)(session->f19C + 0x1F) >> 5) * 4 + 4);
    }
}
