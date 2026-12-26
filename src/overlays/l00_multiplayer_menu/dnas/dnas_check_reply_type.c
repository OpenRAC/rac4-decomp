/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D8CB0 (src/levels/39_multiplayer_menu/L39_004D7740.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct {
    u16 lo : 7;
    u16 flag : 1;
    u16 type : 4;
    u16 hi : 4;
} DnasCheckMessageTypeView;

extern s32 dnas_header_compare(u8 *left, u8 *right, u32 length);

/* Compare the reply header with expected and flag. Return 1 for a
 * match, zero for an error reply or -1. */
s32 dnas_check_reply_type(s32 expected, s32 flag, s32 header) {
    DnasCheckMessageTypeView *fields = (DnasCheckMessageTypeView *)(header + 2);
    u8 wanted[2];
    s32 ret;

    DNAS_BEGIN(func_L00_00514AB0, 0, func_L00_004F9150);
    ret = 0;
    if (fields->type != 4) {
        ret = -1;
        if ((flag & ~1) == 0) {
            wanted[0] = 0;
            wanted[1] = 0;
            ((DnasCheckMessageTypeView *)wanted)->type = expected;
            ((DnasCheckMessageTypeView *)wanted)->flag = flag;
            if (dnas_header_compare((u8 *)fields, wanted, 2) == 0) {
                ret = 1;
            }
        }
    }
    DNAS_END(func_L00_00514AB0, 0, func_L00_004F9150);
    return ret;
}
