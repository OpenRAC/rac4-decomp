/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { u8 b[8]; } NetAddressBytes;
typedef struct { char _p0[0x18]; NetAddressBytes sender_address; s32 sender_port; } DmeRuntime;
extern DmeRuntime *dme_runtime;
s32 func_01EA55E8();
void dme_receive(s32 a0, s32 o, s32 a2, s32 a3, s32 a4);
/* Saves the sender's address and port in the runtime and dispatches the packet without a
   connection, using the current session slot. */
void dme_inject_packet(s32 unused, NetAddressBytes address, s32 port, s32 data, s32 size) {
    dme_runtime->sender_address = address;
    dme_runtime->sender_port = port;
    dme_receive(func_01EA55E8(), 0, 0x100, data, size);
}
