#include "common.h"
#include "names/levels.h"

extern s32 func_005664D0(u32);

/* Byte-swaps a 16-bit port, or returns -1 for port 0. */
s32 net_port_to_wire_mp(u32 port) {
    if (port != 0) {
        return func_005664D0(port & 0xFFFF);
    }
    return -1;
}
