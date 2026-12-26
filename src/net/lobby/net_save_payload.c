/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_memcpy();
extern s32 net_saved_payload_type;
extern u8 net_saved_payload_type_2d[];
extern u8 net_saved_payload_type_12[];

/* Records the payload type in `net_saved_payload_type` and keeps a copy of the payload for type 0x2D (0xC4
   bytes) or 0x12 (0xEC bytes). */
void net_save_payload(s32 type, u8 *payload) {
    net_saved_payload_type = type;
    switch (type) {
    case 0x2D:
        libc_memcpy(net_saved_payload_type_2d, payload, 0xC4);
        return;
    case 0x12:
        libc_memcpy(net_saved_payload_type_12, payload, 0xEC);
        break;
    }
}
