/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/pal/levels.h"
s32 D_00221CC8;
s32 D_00221CD0;
extern u8 D_003AA330[];
/* Returns one of this class's data blocks and writes its size: selector 13 gives 4 bytes, 14
   gives 28, 15 gives 16, anything else returns 0. */
void *creature_get_interface(void *arg0, s32 selector, s32 *size) {
    switch (selector) {
    case 13: *size = 4; return &D_00221CC8;
    case 14: *size = 28; return D_003AA330;
    case 15: *size = 16; return &D_00221CD0;
    default: return 0;
    }
}
