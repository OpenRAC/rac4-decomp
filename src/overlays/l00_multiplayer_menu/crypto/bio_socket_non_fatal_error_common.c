/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004CA268 */

/* Is the id one of the five special ones? */
s32 bio_socket_non_fatal_error_common(s32 arg0) {
    switch (arg0) {
    case 4:
    case 11:
    case 0x47:
    case 0x77:
    case 0x78:
        return 1;
    }
    return 0;
}
