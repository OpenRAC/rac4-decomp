/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern u16 rt_sha1_order_marker[];

/* Sets *out_flag to 1 when the high byte of the marker halfword is 0x23, else 0; used to pick the
   byte order for SHA-1. */
void rt_sha1_select_order(s32 *out_flag) {
    if (((u16) rt_sha1_order_marker[0] >> 8) == 0x23) {
        *out_flag = 1;
        return;
    }
    *out_flag = 0;
}
