/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char pad[0x138];
    s32 connection;
} NetObjectContext;

extern NetObjectContext *net_object_context;
extern s32 *net_client_records_short;

/* Returns the record for client index i of the current connection, or 0 when the connection,
   index or table is invalid. */
s32 net_client_record_get(s32 connection, u32 client_index) {
    if (net_object_context != 0 && connection != 0 && connection == net_object_context->connection &&
        client_index < 0x100 && net_client_records_short != 0) {
        return net_client_records_short[client_index];
    }
    return 0;
}
