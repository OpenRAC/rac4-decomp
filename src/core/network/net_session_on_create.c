#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_object_get_data(s32 *arg0, s32 arg1);
void *match_setup = 0;

/* Creation callback for the replicated session object: looks the object up by its handle and, if
   there is no current session, makes it the current one and remembers the handle at +0x1C0. */
void net_session_on_create(s32 unused, s32 handle) {
    s32 object = 0;
    if (net_object_get_data(&object, handle) == 0 && match_setup == 0) {
        u8 *session = *(u8 **)(object + 0x1C);
        match_setup = session;
        *(s32 *)(session + 0x1C0) = handle;
    }
}
