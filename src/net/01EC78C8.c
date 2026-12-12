/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_01EC7878(s32 session);

s32 func_01EC78C8(s32 session) {
    return func_01EC7878(session) != 0;
}
