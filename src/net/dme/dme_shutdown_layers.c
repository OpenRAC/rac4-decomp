/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dme_free_slot(s32 *arg0);
extern s32 dme_free_all_slots(void);
extern s32 dme_connection_at(u32 index);
extern s32 dme_close_connection(void *o);
extern s32 dme_stop_probes(void);
extern s32 dme_dispatch_destroy(void);
extern s32 net_session_api[];
extern u8 *dme_stream_api[];
extern u8 *net_object_context[];
extern s32 D_00167F40[];
extern s32 dme_room_clock_running[];
extern s32 dme_peer_transport_initialized[];

/* Shuts the net layer down: runs the handle's methods, clears the four slots and the flags. */
s32 dme_shutdown_layers(void) {
    s32 s2;
    s32 temp;
    s32 v;

    dme_stop_probes();
    if (net_object_context[0] != NULL) {
        v = *(s32 *)(net_object_context[0] + 0x138);
        if (v != 0) {
            ((void (*)(s32))(*(s32 *)(net_object_context[0] + 0x1C)))(v);
        }
        ((s32 (*)(u8 *))(*(s32 *)(net_object_context[0] + 0xA4)))(net_object_context[0]);
        ((s32 (*)(void))(*(s32 *)(net_object_context[0] + 0x58)))();
        ((void (*)(void))(*(s32 *)(net_object_context[0] + 0x60)))();
        if (*(s32 *)(net_object_context[0] + 0x130) != 0) {
            dme_free_slot((s32 *)(net_object_context[0] + 0x130));
        }
        ((void (*)(u8 *))(*(s32 *)(net_object_context[0] + 0xF4)))(net_object_context[0]);
    }
    s2 = 0;
    dme_dispatch_destroy();
    do {
        temp = dme_connection_at(s2++);
        if (temp != 0) {
            if ((dme_stream_api[0] != NULL) && (((s32 (*)(s32))(*(s32 *)(dme_stream_api[0] + 0x18)))(temp) != 0)) {
                ((s32 (*)(s32))(*(s32 *)(dme_stream_api[0] + 0x8)))(temp);
            }
            dme_close_connection((void *)temp);
        }
    } while (s2 < 4);
    dme_free_all_slots();
    if (dme_peer_transport_initialized[0] != 0) {
        ((s32 (*)(void))(*(s32 *)((u8 *)D_00167F40[0] + 0x70)))();
        dme_peer_transport_initialized[0] = 0;
    }
    if (net_session_api[0] != 0) {
        ((void (*)(void))(*(s32 *)((u8 *)net_session_api[0] + 0x10)))();
    }
    dme_room_clock_running[0] = 0;
    return 0;
}
