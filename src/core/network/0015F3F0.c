#include "common.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x15AC]; s32 a[16]; s32 n; } Type1;
extern Type1 online_session_state;
/* Empties the 16-entry ring of the network state: every entry to -1 and the write index to 0. */
void func_0015F3F0(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        online_session_state.a[i] = -1;
    }
    online_session_state.n = 0;
}
