/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 net_session_mutex[];
extern s32 dme_lock_release(void *, s32 *);
// Calls the context helper without requesting its optional output.
s32 net_session_unlock(void) {
    return dme_lock_release(net_session_mutex, NULL);
}
