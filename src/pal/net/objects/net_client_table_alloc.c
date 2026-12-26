/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x128];
    s32 f128;
} NetObjectContext;

extern s32 net_client_records;
extern s32 dme_alloc_zeroed(u32 size);
extern void libc_memset(void *dest, s32 value, s32 size);

/* Allocates and zeros the buffer and resets the associated state field. */
void net_client_table_alloc(void)
{
    NetObjectContext *state;
    s32 *buffer = &net_client_records;

    *buffer = dme_alloc_zeroed(0x400);
    state = (NetObjectContext *)net_object_context;
    if (state != NULL) {
        state->f128 = 0;
    }
    libc_memset((void *)*buffer, 0, 0x400);
}
