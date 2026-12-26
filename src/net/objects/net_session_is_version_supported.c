/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Returns true for a role below 2 and a version of major 2 or higher, or major 1 with minor 9 or
   higher. */
s32 net_session_is_version_supported(u32 role, u8 major, u8 minor)
{
    return role < 2 && major != 0 && (major >= 2 || minor >= 9);
}
