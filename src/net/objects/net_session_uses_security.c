/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 net_session_query_encryption(s32 session);

/* Returns 1 when the hook query for the session is non-zero; probably whether security is in
   use. */
s32 net_session_uses_security(s32 session) {
    return net_session_query_encryption(session) != 0;
}
