/* cflags: @ee296 @eeas -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 dnas_resolver_semaphore;
extern s32 D_L00_00498D74;
extern s32 dnas_transport_thread_id;
extern s32 poll_sema(s32);
extern void net_socket_abort_default_mp(s32);
extern void dnas_transport_abort_net_waits(s32);

/* Cancels the pending network wait: shuts down the socket when the resolver semaphore is free,
   otherwise releases the resolver thread. Returns that result. */
void dnas_transport_interrupt(void)
{
    if (poll_sema(dnas_resolver_semaphore) < 0) {
        net_socket_abort_default_mp(D_L00_00498D74);
    } else {
        dnas_transport_abort_net_waits(dnas_transport_thread_id);
    }
}
