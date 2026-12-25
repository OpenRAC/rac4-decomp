/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"

typedef struct {
    u8 pad0[4];
    u8 tag[6];
} DnasReadTagView;

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9650(s32, s32, s32, u32);

/* Copy the record's six-byte tag to dst and return its length. */
s32 func_L00_004F0F88(u8 *dst, u8 *record) {
    DnasReadTagView *view = (DnasReadTagView *)record;
    s32 i;

    DNAS_BEGIN(func_L00_004F0F88, 0, func_L00_004F9650);
    for (i = 0; i < 6; i++) {
        dst[i] = view->tag[i];
    }
    DNAS_END(func_L00_004F0F88, 0, func_L00_004F9650);
    return 6;
}
