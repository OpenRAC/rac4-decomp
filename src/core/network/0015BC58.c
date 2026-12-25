/* cflags: -G0 */
#include "common.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Request completion callback: clears the pending byte at offset 0x610 of the network state and
   stores the reply's word at 0x18, probably its status. */
void func_0015BC58(u8 *reply) {
    online_session_state[0x610] = 0;
    *(s32 *)(online_session_state + 0x614) = *(s32 *)(reply + 0x18);
}
