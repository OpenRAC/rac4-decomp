/* cflags: @ee296 -O2 -G0 */
#include "net_configured_address.h"
#include "names/net.h"

/* Clears the session's +0x84 and calls its completion callback with the status, address and tag.
   Does nothing without a session. */
void net_endpoint_on_address_lookup_done(s32 arg0, s32 status, s32 arg2, NetAddressWords address, s32 tag, NetAddressSession *session) {
    if (session != NULL) {
        session->f84 = 0;
        session->fB0(session, status, address, tag, session->fB4);
    }
}
