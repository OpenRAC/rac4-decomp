/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

/* Copies the six bytes behind the four-byte header of a record and returns their number. */
s32 dnas_write_record_tag(u8 *out, u8 *record) {
    s32 i;
    u8 *data;

    DNAS_BEGIN(func_L00_004F0A88, 0, func_L00_004F9150);
    data = record + 4;
    for (i = 0; i < 6; i++) {
        out[i] = data[i];
    }
    DNAS_END(func_L00_004F0A88, 0, func_L00_004F9150);
    return 6;
}
