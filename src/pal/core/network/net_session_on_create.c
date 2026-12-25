#include "common.h"
#include "pal/mask_state.h"
#include "names/pal/core.h"

u8 *D_L00_0021E070 = 0;
extern s32 func_01EC94C0(s32 *, s32);

/* Creation callback for the replicated session object: looks the object up by its handle and, if
   there is no current session, makes it the current one and remembers the handle at +0x1C0. */
void net_session_on_create(s32 unused, s32 handle) {
    s32 object = 0;

    if (func_01EC94C0(&object, handle) == 0 && D_L00_0021E070 == NULL) {
        D_L00_0021E070 = *(u8 **)((u8 *)(u32)object + 0x1C);
        *(s32 *)(D_L00_0021E070 + 0x1C0) = handle;
    }
}
