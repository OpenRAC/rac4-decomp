/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *libc_memcpy(void *, const void *, u32);
extern s32 net_saved_payload_type;
extern u8 D_1B76C0[];
extern u8 D_1B7788[];

/* Copies the request record that the saved kind (0x12 or 0x2D) names. */
void net_load_saved_payload(u8 *a0) {
    if (net_saved_payload_type == 0x12)
        goto L12;
    if (net_saved_payload_type == 0x2D)
        libc_memcpy(a0, D_1B76C0, 0xC4);
    goto out;
L12:
    libc_memcpy(a0, D_1B7788, 0xEC);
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

extern s32 func_01ED55A0(void);
extern void func_01ED5590(s32);
extern void net_get_saved_payload_type(s32 *);
extern void *func_01ED5638(void *);
extern s32 net_send_message(s32, s32, s32, void *);

/* Sends the pending request of the saved kind, when one is waiting; returns -10 on failure. */
s32 func_01ED5778(void)
{
    Request12 first;
    Request2D second;
    s32 kind[4];
    s32 result = 0;

    if (func_01ED55A0() == 2) {
        func_01ED5590(0);
        return -10;
    }
    if (func_01ED55A0() == 1) {
        func_01ED5590(0);
        net_get_saved_payload_type(kind);
        switch (kind[0]) {
        case 0x2D:
            net_load_saved_payload(&first);
            func_01ED5638(first.record);
            result = net_send_message(1, 0xF3, 0xC4, &first);
            break;
        case 0x12:
            net_load_saved_payload(&second);
            func_01ED5638(second.record);
            result = net_send_message(1, 0x1F, 0xEC, &second);
            break;
        }
    }
    return result ? -10 : 0;
}
