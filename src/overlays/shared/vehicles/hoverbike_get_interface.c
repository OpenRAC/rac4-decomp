/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"
extern s32 hoverbike_interface;
extern u8 hoverbike_tuning[];
/* Returns one of the hoverbike's data blocks and writes its size: index 0 is 4 bytes at
   `hoverbike_interface`, index 6 the 0xD0-byte tuning at `hoverbike_tuning`. */
void *hoverbike_get_interface(s32 arg0, s32 index, u32 *size) {
    switch (index) {
    case 0:
        *size = 4;
        return &hoverbike_interface;
    case 6:
        *size = 0xD0;
        return hoverbike_tuning;
    default:
        return 0;
    }
}
