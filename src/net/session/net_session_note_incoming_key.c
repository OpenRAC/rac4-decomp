/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct IncomingKey {
    s32 key;
    s32 first_seen_clock;
    s32 f8;
} IncomingKey;

typedef struct IncomingKeyTable {
    s32 connection;
    IncomingKey ents[32];
} IncomingKeyTable;

extern s32 net_clock_get();
extern void net_conn_reject();

/* Looks up key in the 32-entry table; when absent, claims the first empty entry (`net_clock_get`) or reports a full table (`net_conn_reject`). */
s32 net_session_note_incoming_key(IncomingKeyTable *t, s32 key)
{
    u32 i;
    u32 slot;
    s32 k;

    slot = 32;
    for (i = 0; i < 32; i++) {
        k = t->ents[i].key;
        if (k == key) {
            return 0;
        }
        if (k == 0 && slot == 32) {
            slot = i;
        }
    }
    if (slot != 32) {
        t->ents[slot].key = key;
        net_clock_get(&t->ents[slot].first_seen_clock);
    } else {
        net_conn_reject(t->connection);
    }
    return 0;
}
