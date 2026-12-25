/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "net_configured_address.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad[0x58];
    s32 (*handler)(NetAddressWords, NetAddressWords);
} Object;

extern void *rt_socket_api;

/* Return the configured address comparison result. */
s32 func_01EA8BD0(NetAddressWords arg0, NetAddressWords arg1) {
    return ((Object *)rt_socket_api)->handler(arg0, arg1);
}
