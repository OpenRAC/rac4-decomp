/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 _p0[3]; s32 state; s32 _p10[4]; s32 connected; } Ent_24;
typedef struct { Ent_24 *ents[256]; Ent_24 *self; char _p404[0x5C]; s32 count; } Obj_464;
typedef struct { u32 bits[8]; s32 lo; s32 hi; } Bits_28;
typedef struct { s32 n; Bits_28 b; } Out_2c;
extern void *libc_memset(void *, s32, s32);
extern s32 dme_include_recipient(Bits_28 *, s32);
/* Builds a mask of the other connected clients whose state is 4 or 5. Returns 0, or 0x17 for
   null arguments. */
s32 dme_get_recipients_in_state_4_or_5(Obj_464 *connection, Out_2c *targets) {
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
        Ent_24 *client = connection->ents[i];
        if (client != connection->self && client != 0 && client->connected != 0 && (client->state == 4 || client->state == 5)) {
            dme_include_recipient(&targets->b, i);
        }
    }
    return 0;
}
