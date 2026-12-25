/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct {
    char pad[0x138];
    s32 f138;
} Type1;

extern Type1 *net_object_context;
extern s32 *D_1B6A50;

/* Returns the record for client index i of the current connection, or 0 when the connection,
   index or table is invalid. */
s32 func_01EC8EA8(s32 connection, u32 client_index) {
    if (net_object_context != 0 && connection != 0 && connection == net_object_context->f138 &&
        client_index < 0x100 && D_1B6A50 != 0) {
        return D_1B6A50[client_index];
    }
    return 0;
}
