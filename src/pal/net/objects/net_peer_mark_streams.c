/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"
typedef struct {
    char pad[0x10];
    unsigned int f10;
    unsigned int f14;
} Arg;

/* Mark the transfer records in the requested range active. */
void net_peer_mark_streams(Arg *arg0) {
    unsigned int i;
    NetStreamRecord *p;

    if (arg0 == 0) {
        return;
    }
    if (arg0->f10 >= ((NetTransferRecordTable *)net_object_context)->stream_capacity) {
        return;
    }
    for (i = 0; i < arg0->f14; i++) {
        p = func_01EC9A08(i + arg0->f10);
        if (p == 0) {
            continue;
        }
        p->f0 = 1;
    }
}
