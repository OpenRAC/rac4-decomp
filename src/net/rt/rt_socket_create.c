/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void *rt_socket_reset(s32 *p);
extern s32 *rt_socket_allocate(void);
extern s32 rt_socket_free(s32 a0);
extern s32 rt_socket_api[];

typedef struct Pk16 {
    u64 a;
    u64 b;
} __attribute__((packed)) Pk16;

typedef struct RtCreateAddress {
    u32 f0;
    u32 f4;
} RtCreateAddress;

typedef struct RtSocketApi {
    s32 f0;
    s32 f4;
    s32 (*open_socket)(void *, RtCreateAddress, void *, void *, void *);
} RtSocketApi;

/* Allocates a request, copies or clears its 16-byte payload, sends it through the vtable and frees it on error. */
s32 rt_socket_create(void **socket_out, RtCreateAddress address, s32 port, Pk16 *options) {
    u8 *socket;
    u8 *socket_options;
    s32 status;

    *socket_out = 0;
    socket = (u8 *)rt_socket_allocate();
    if (socket == 0) {
        return 3;
    }
    socket_options = socket + 0xC;
    if (options != 0) {
        *(Pk16 *)socket_options = *options;
    } else {
        rt_socket_reset((s32 *)socket_options);
    }
    *(s32 *)(socket + 0x1C) = port;
    status = ((RtSocketApi *)rt_socket_api[0])->open_socket(socket + 8, address, socket + 0x1C, socket_options, socket + 0x20);
    if (status != 0) {
        rt_socket_free((s32)socket);
        return status;
    }
    *socket_out = socket;
    *(s32 *)(socket + 4) = 1;
    return status;
}
