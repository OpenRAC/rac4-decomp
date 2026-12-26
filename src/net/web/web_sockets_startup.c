/* cflags: -fno-schedule-insns */
#include "net_configured_address.h"
#include "names/net.h"
extern void rt_socket_startup();
extern void rt_socket_update();
extern void rt_address_to_string(void *, s64);

typedef union __attribute__((packed)) {
    u64 v;
    NetAddressWords words;
} Type1;

/* Calls three helpers, copies 8 bytes of a stack buffer through a temporary, and passes them to `rt_address_to_string`. */
void web_sockets_startup(void) {
    Type1 buf;
    u8 sp10[0x20];
    Type1 tmp;

    rt_socket_startup();
    rt_socket_update();
    rt_get_local_address(&buf.words.f0);
    tmp = buf;
    rt_address_to_string(sp10, tmp.v);
}
