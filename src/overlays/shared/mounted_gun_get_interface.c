/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
extern u8 D_003ABFA0[];
extern u8 D_003ABFC0[];
/* Returns a moby class's interface table for id 14 or 8 (probably) and stores its size in bytes,
   or returns 0 for other ids. */
void *mounted_gun_get_interface(s32 arg0, s32 id, u32 *size) {
    switch (id) {
    case 14: *size = 0x1C; return D_003ABFA0;
    case 8: *size = 0x24; return D_003ABFC0;
    }
    return 0;
}
