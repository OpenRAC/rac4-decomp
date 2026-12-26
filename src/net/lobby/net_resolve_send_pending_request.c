/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_saved_payload_type;
extern u8 net_saved_payload_type_2d[];
extern u8 net_saved_payload_type_12[];

/* Copies the request record that the saved kind (0x12 or 0x2D) names. */
void net_load_saved_payload(u8 *a0) {
    if (net_saved_payload_type == 0x12)
        goto L12;
    if (net_saved_payload_type == 0x2D)
        libc_memcpy(a0, net_saved_payload_type_2d, 0xC4);
    goto out;
L12:
    libc_memcpy(a0, net_saved_payload_type_12, 0xEC);
out:
    return;
}

typedef struct {
    u8 data[0x94];
    u8 record[0x3C];
} Request12;

typedef struct {
    u8 data[0xBC];
    u8 record[0x34];
} Request2D;

extern s32 net_resolve_get_state(void);
extern void net_resolve_set_state(s32);
extern void net_get_saved_payload_type(s32 *);
extern void *net_resolve_load_address(void *);
extern s32 net_send_message(s32, s32, s32, void *);

/* Sends the pending request of the saved kind, when one is waiting; returns -10 on failure. */
s32 net_resolve_send_pending_request(void)
{
    Request12 first;
    Request2D second;
    s32 kind[4];
    s32 result = 0;

    if (net_resolve_get_state() == 2) {
        net_resolve_set_state(0);
        return -10;
    }
    if (net_resolve_get_state() == 1) {
        net_resolve_set_state(0);
        net_get_saved_payload_type(kind);
        switch (kind[0]) {
        case 0x2D:
            net_load_saved_payload(&first);
            net_resolve_load_address(first.record);
            result = net_send_message(1, 0xF3, 0xC4, &first);
            break;
        case 0x12:
            net_load_saved_payload(&second);
            net_resolve_load_address(second.record);
            result = net_send_message(1, 0x1F, 0xEC, &second);
            break;
        }
    }
    return result ? -10 : 0;
}
