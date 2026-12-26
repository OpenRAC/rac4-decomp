/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B9570 (src/levels/39_multiplayer_menu/L39_004B9160.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_socket;
extern s32 dnas_transport_thread_id;
extern s32 func_00498D80;
extern s32 poll_sema(s32);
extern void net_socket_abort_default_mp(void *);
extern s32 dnas_transport_abort_net_waits(void);

/* Cancels the pending network wait: shuts down the socket when the resolver semaphore is free,
   otherwise releases the resolver thread. Returns that result. */
s32 dnas_transport_interrupt(void) {
    s32 result;

    if (poll_sema(func_00498D80) < 0) {
        result = ((s32 (*)(s32))net_socket_abort_default_mp)(dnas_socket);
    } else {
        result = ((s32 (*)(s32))dnas_transport_abort_net_waits)(dnas_transport_thread_id);
    }
    return result;
}
