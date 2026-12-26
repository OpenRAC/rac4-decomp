/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct NetObjectContext {
    u8 pad0[0x128];
    s32 f128;
} NetObjectContext;

void net_client_record_free(s32, s32);
extern NetObjectContext *net_object_context;
extern s32 net_client_records[];

/* Frees all 256 client records and clears the manager's word at +0x128. */
void net_client_records_free_all(s32 connection)
{
    s32 i;

    if (connection != 0 && net_client_records[0] != 0) {
        for (i = 0; i < 0x100; i++) {
            net_client_record_free(connection, i);
        }
    }
    if (net_object_context != NULL) {
        net_object_context->f128 = 0;
    }
}
