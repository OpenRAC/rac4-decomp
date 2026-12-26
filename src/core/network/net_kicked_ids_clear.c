#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x15AC]; s32 a[16]; s32 n; } KickedIdRing;
extern KickedIdRing online_session_state;
/* Empties the 16-entry ring of the network state: every entry to -1 and the write index to 0. */
void net_kicked_ids_clear(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        online_session_state.a[i] = -1;
    }
    online_session_state.n = 0;
}
