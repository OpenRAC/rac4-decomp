/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"

typedef struct {
    s32 w[12];
} Info;

typedef struct {
    s32 valid;
    s32 failed;
    Info info;
} NetworkStatus;

extern void net_resolve_set_state(s32);
extern void net_resolve_save_address(Info *);

/* Forward valid status data and report its result. */
void net_resolve_on_complete(NetworkStatus *status)
{
    if (status->failed != 0) {
        net_resolve_set_state(2);
        return;
    }
    if (status->valid == 0) {
        net_resolve_set_state(2);
        return;
    }
    net_resolve_save_address(&status->info);
    /* Only the two error paths tail-call the status setter. */
    do {
        net_resolve_set_state(1);
    } while (0);
}
