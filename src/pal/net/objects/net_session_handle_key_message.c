/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x2C];
    s32 (*key_received)(s32, s32, u8 *);
} NetCallbacks;
extern NetCallbacks *net_callbacks_pal;
extern s32 dme_read_le16(u8 *arg0, u16 *arg1);
extern s32 net_session_send_join_request(s32 *);

/* Strips an optional 16-bit id from a 0x40-byte payload, hands it to the callback and advances the state. */
s32 net_session_handle_key_message(s32 *session, s32 message_type, u8 *data, s32 size) {
    u16 sender;
    s32 sender_index;
    s32 ret;

    sender_index = 0xFFFF;
    if (message_type == 0x1B) {
        dme_read_le16(data, &sender);
        data += 2;
        sender_index = sender;
        size -= 2;
    }
    if (size != 0x40) {
        return 2;
    }
    (*net_callbacks_pal->key_received)(session[0] & 0x7FFFFFFF, sender_index, data);
    if (session[2] == 3) {
        ret = net_session_send_join_request(session);
        if (ret != 0) {
            return ret;
        }
        session[2] = 4;
    }
    return 0;
}
