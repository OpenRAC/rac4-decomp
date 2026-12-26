/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

void *libc_memset(void *, s32, s32);
void *dme_get_client(void);

/* Looks up the client record and clears it. Returns it, or null when there is none. */
void *dme_reset_client(void)
{
    void *client = dme_get_client();

    if (client != NULL) {
        client = libc_memset(client, 0, 0x2C);
    }
    return client;
}
