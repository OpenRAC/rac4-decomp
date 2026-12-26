/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004B4D90 (src/levels/39_multiplayer_menu/L39_004B3230.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_menu_block_driver(s32, s32, s32, u32);

typedef struct {
    u8 pad0[4];
    u8 tag[6];
} DnasReadTagView;

/* Copy the six-byte tag at src into record and return 6. */
s32 dnas_read_record_tag(u8 *src, u8 *record) {
    DnasReadTagView *view = (DnasReadTagView *)record;
    s32 i;

    DNAS_BEGIN(func_L00_004F0B90, 0, func_L00_004F9150);
    for (i = 0; i < 6; i++) {
        view->tag[i] = src[i];
    }
    DNAS_END(func_L00_004F0B90, 0, func_L00_004F9150);
    return 6;
}
