/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"
#include "names/level_00.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);
extern u8 dnas_challenge_leading_byte;
extern s32 dnas_read_ack_leading_byte(u8 *);

/* Reads the acknowledgement from data and checks the length; returns it, or -106 on a mismatch. */
s32 dnas_read_acknowledgement(u8 *data, s32 length) {
    u8 *cursor = data + dnas_read_ack_leading_byte(data);
    s32 n;

    if (dnas_challenge_leading_byte) {
        DNAS_BEGIN(func_L00_00515308, 0, func_L00_004F9150);
        DNAS_END(func_L00_00515308, 0, func_L00_004F9150);
    }
    n = cursor - data;
    if (length != n) return -0x6A;
    return n;
}
