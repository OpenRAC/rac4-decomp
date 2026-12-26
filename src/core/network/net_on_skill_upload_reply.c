/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 online_session_state[];

/* Request completion callback: clears the pending byte at offset 0x62C of the network state and
   stores the reply's word at 0x18, probably its status. */
void net_on_skill_upload_reply(u8 *reply) {
    online_session_state[0x62C] = 0;
    *(s32 *)(online_session_state + 0x630) = *(s32 *)(reply + 0x18);
}
