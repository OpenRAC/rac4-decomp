/* cflags: @ee296 -O2 -G0 */
#include "common.h"

#include "net_configured_address.h"

typedef struct {
    u8 pad[0x58];
    s32 (*handler)(NetAddressWords, NetAddressWords);
} Object;

extern void *D_00167F34;

/* Return the configured address comparison result. */
s32 func_01EA8BD0(NetAddressWords arg0, NetAddressWords arg1) {
    return ((Object *)D_00167F34)->handler(arg0, arg1);
}
