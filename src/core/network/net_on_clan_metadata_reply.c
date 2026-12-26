/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Request completion callback: clears the pending byte at offset 0x624 of the network state and
   stores the reply's word at 0x18, probably its status. */
void net_on_clan_metadata_reply(u8 *reply) {
    online_session_state[0x624] = 0;
    *(s32 *)(online_session_state + 0x628) = *(s32 *)(reply + 0x18);
}
