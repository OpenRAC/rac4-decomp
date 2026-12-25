/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { s32 a; s32 b; } Type1;
/* Copies out the 8-byte address at +0xC and the word at +0x18, probably the result of the query.
   Returns 0xD6DA while a query is running. */
s32 func_01EC27F8(u8 *query, Type1 *address, s32 *port) {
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
    *address = *(Type1 *)(query + 0xC);
    *port = *(s32 *)(query + 0x18);
    return 0;
}
