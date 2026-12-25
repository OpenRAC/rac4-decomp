/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01EC7878(s32 session);

/* Returns 1 when the hook query for the session is non-zero; probably whether security is in
   use. */
s32 func_01EC78C8(s32 session) {
    return func_01EC7878(session) != 0;
}
