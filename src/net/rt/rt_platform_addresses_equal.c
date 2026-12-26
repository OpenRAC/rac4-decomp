/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct {
    s32 ip;
    s32 f4;
} PlatformAddressPair;

/* Compare the first words of two eight-byte values passed by value. */
s32 rt_platform_addresses_equal(PlatformAddressPair arg0, PlatformAddressPair arg1) {
    return arg0.ip == arg1.ip;
}
