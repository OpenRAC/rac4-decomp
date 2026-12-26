/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct NetSession NetSession;
struct NetSession {
    char _p0[0x198];
    void *relay_table;
    u16 peer_capacity;
};

void libc_memset(void *, s32, s32);
s32 net_relay_add_member(NetSession *, s8);

/* Clears the relay table (three links per member) and adds members 0 to arg1-1 one by one.
   Returns 0 or the first error. */
s32 net_relay_build_table(NetSession *session, u32 member_count) {
    u32 i;
    s32 result;

    libc_memset(session->relay_table, -1, session->peer_capacity * 3);
    for (i = 0; i < member_count; i++) {
        result = net_relay_add_member(session, i);
        if (result != 0) {
            return result;
        }
    }
    return 0;
}
