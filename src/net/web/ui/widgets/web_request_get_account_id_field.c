#include "common.h"
#include "names/net.h"

/* Returns the address of the member at +0x244. */
s32 web_request_get_account_id_field(s32 arg0) {
    return arg0 + 0x244;
}
