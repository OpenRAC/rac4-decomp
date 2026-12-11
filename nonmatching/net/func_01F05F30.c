/* Not matching yet: BYTES 8/188 (tools/try_func.py func_01F05F30 --diff). Not part of the build. */
/* Complete 100-slot view and canonical allocator declaration; the index and slot-address registers remain exchanged. */
/* cflags: @ee296 -Os -G0 -fno-gcse -mno-split-addresses -fno-strict-aliasing */
#include "common.h"

#include "network_diagnostic.h"
extern char D_0019E200[];
#include "network_allocator.h"

typedef struct { u8 pad00[8]; s32 f8; } Type2;
typedef struct { s32 f0; u8 pad04[0x18]; } Type3;
typedef struct {
    u8 pad00[0x80]; Type2 *f80;
    u8 pad84[0xC0 - 0x84]; Type3 *fC0[100];
    s32 f250; s32 f254; s32 f258;
} Type1;
s32 func_01F05F30(Type1 *arg0, s32 arg1) {
    Type3 *slot;
    s32 idx;
    if (arg1 == 0) func_01F0C090(D_0019E200, 0x253);
    if (arg0->f250 >= 0x65) func_01F0C090(D_0019E200, 0x254);
    if (arg0->f258 < arg0->f250) {
        slot = func_01EF04A4(arg0->f80->f8, 0x1C, 0, 0x258, D_0019E200);
        idx = arg0->f258;
        slot->f0 = arg1;
        arg0->f258 = idx + 1;
        arg0->fC0[idx] = slot;
        return 1;
    }
    return 0;
}
