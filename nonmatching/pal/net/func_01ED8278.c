/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * BYTES 29/184 (12 words differ).
 * The halfword store, callback and cookie stores, and pair of source loads are interleaved
 * differently at +0x44 through +0x78. The mutable request spans 0x30 bytes and the last
 * transport argument is passed as an EE address word. The scratch D_1BC948, D_1BCB40 and
 * D_1BD290 spellings still need reconciliation with the now-shared request header and verified
 * PAL bindings.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED8278__pal nonmatching/pal/net/func_01ED8278.c --diff
 */
#include "common.h"

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern s16 D_00169CD8;
extern s32 D_1BC948;
extern s32 D_1BCB40;
extern s32 D_1BD290[];
extern s32 func_01ED5DD0(s32, s32, s32, s32);

typedef struct {
    u8 prefix[0x14];
    u8 state;
    u8 padding[3];
    s32 fields[6];
} RequestRecord;

/* Records the request arguments and starts job 0x12. */
s32 func_01ED8278__pal(RequestRecord *obj, s32 arg1, s32 arg2)
{
    s32 v28;
    s32 v2C;

    obj->state = 0;
    if (D_00169CD0 != 1) {
        return -15;
    }
    if (D_00169CD4 == 0) {
        return -16;
    }
    D_1BCB40 = arg1;
    D_00169CD8 = 0;
    v28 = obj->fields[4];
    v2C = obj->fields[5];
    D_1BD290[5] = v28;
    D_1BD290[4] = v2C;
    D_1BC948 = arg2;
    D_1BD290[0] = obj->fields[0];
    D_1BD290[1] = obj->fields[1];
    D_1BD290[2] = obj->fields[2];
    D_1BD290[3] = obj->fields[3];
    return func_01ED5DD0(4, 0x12, 0x30, (s32)obj) == 0 ? 0 : -5;
}
