/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void **net_client_records;
extern void *dme_alloc_zeroed(s32);
/* Allocates a 0x24-byte record for client index i, stores it in the table and returns it. */
void *net_client_record_alloc(s32 connection, u32 client_index) {
    void *record;
    if (client_index >= 0x100) {
        return 0;
    }
    if (connection == 0) {
        return 0;
    }
    record = dme_alloc_zeroed(0x24);
    net_client_records[client_index] = record;
    return record;
}
