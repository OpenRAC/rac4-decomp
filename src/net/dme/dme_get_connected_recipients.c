/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 _p0[8]; s32 connected; } DmeClient;
typedef struct { DmeClient *ents[256]; DmeClient *self; char _p404[0x5C]; s32 count; } DmeConnection;
typedef struct { u32 bits[8]; s32 lo; s32 hi; } Bits_28;
typedef struct { s32 n; Bits_28 b; } Out_2c;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_include_recipient(Bits_28 *, s32);
/* Builds a mask of every other connected client of a connection, over slots below its count.
   Returns 0, or 0x17 for null arguments. */
s32 dme_get_connected_recipients(DmeConnection *connection, Out_2c *targets) {
    s32 i;
    if (connection == 0) {
        return 0x17;
    }
    if (targets == 0) {
        return 0x17;
    }
    libc_memset(targets, 0, sizeof(*targets));
    targets->n = 0x100;
    targets->b.hi = connection->count;
    for (i = 0; i < connection->count; i++) {
        DmeClient *client = connection->ents[i];
        if (client != 0 && client != connection->self && client->connected != 0) {
            dme_include_recipient(&targets->b, i);
        }
    }
    return 0;
}
