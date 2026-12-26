/* cflags: -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u8 str_rt_udp_version_2_10_19[];

/* Returns the address of `str_rt_udp_version_2_10_19`. */
void *net_udp_get_version(void) {
    return str_rt_udp_version_2_10_19;
}
