/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D3E90 (src/levels/39_multiplayer_menu/L39_004D2AF8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

extern u8 D_0049E770[];
extern s32 dnas_compare_bytes_protected(u8 *, u8 *, u32);
extern s32 dnas_verify_input_signature(u8 *);

/* Check the input identification field and signature before device startup.
 * Return 1 for valid data, zero or a negative status otherwise. */
s32 dnas_validate_input(s32 input) {
    s32 ret;

    DNAS_BEGIN(func_L00_0050FC90, 0, func_L00_005336A0);
    ret = 0;
    if (dnas_compare_bytes_protected((u8 *)input + 0xFC80, D_0049E770, 0x20) == 0) {
        ret = dnas_verify_input_signature((u8 *)input);
    }
    DNAS_END(func_L00_0050FC90, 0, func_L00_005336A0);
    return ret;
}
