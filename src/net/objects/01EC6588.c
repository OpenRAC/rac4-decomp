/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2C];
    s32 (*f2C)(s32, s32, u8 *);
} Type1;
extern Type1 *net_callbacks;
extern s32 dme_read_le16(u8 *arg0, u16 *arg1);
extern s32 func_01EC5328(s32 *);

/* Strips an optional 16-bit id from a 0x40-byte payload, hands it to the callback and advances the state. */
s32 func_01EC6588(s32 *session, s32 message_type, u8 *data, s32 size) {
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
    (*net_callbacks->f2C)(session[0] & 0x7FFFFFFF, sender_index, data);
    if (session[2] == 3) {
        ret = func_01EC5328(session);
        if (ret != 0) {
            return ret;
        }
        session[2] = 4;
    }
    return 0;
}
