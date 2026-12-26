/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 a; s32 b; } NetAddressValue;
/* Copies out the 8-byte address at +0xC and the word at +0x18, probably the result of the query.
   Returns 0xD6DA while a query is running. */
s32 net_address_query_get_result(u8 *query, NetAddressValue *address, s32 *port) {
    if (query == NULL) {
        return 2;
    }
    if (*(s32 *)(query + 0x3C) != 0) {
        return 0xD6DA;
    }
    if (address == NULL) {
        return 2;
    }
    if (port == NULL) {
        return 2;
    }
    *address = *(NetAddressValue *)(query + 0xC);
    *port = *(s32 *)(query + 0x18);
    return 0;
}
