#include "common.h"
#include "names/net.h"

/* Returns the address of the member at +0x224. */
s32 web_request_get_user_name_field(s32 arg0) {
    return arg0 + 0x224;
}
