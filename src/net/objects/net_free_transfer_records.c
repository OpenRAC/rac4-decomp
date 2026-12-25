/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void dme_free_slot(s32 *);
/* Frees the data buffer and queue of every transfer record. Returns 0. */
s32 net_free_transfer_records(void) {
    u32 i;
    if (net_context.f130 == 0) {
        return 0;
    }
    for (i = 0; i < ((NetTransferRecordTable *)net_object_context)->f10C; i++) {
        if (net_context.f130[i].f10 != 0) {
            dme_free_slot(&net_context.f130[i].f10);
        }
        if (&net_context.f130[i].queue != 0) {
            func_01EA6D00(&net_context.f130[i].queue);
        }
    }
    return 0;
}
