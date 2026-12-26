/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 a; u32 b; } NetAddress;
extern void rt_address_clear(NetAddress *);
/* Returns the special send address of a connection, or a cleared address when connection is
   null. */
NetAddress dme_get_target_address(u8 *connection) {
    NetAddress address;
    rt_address_clear(&address);
    if (connection != NULL) {
        address = *(NetAddress *)(connection + 0x410);
    }
    return address;
}
