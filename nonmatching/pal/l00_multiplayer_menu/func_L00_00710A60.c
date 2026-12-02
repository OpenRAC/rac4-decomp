/* cflags: -fno-cse-follow-jumps -mno-split-addresses */
/* PAL SCES_532.85. SIZE 316/320. Request stores and indexed table addressing are scheduled differently. Context and table layouts require verification.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00710A60 nonmatching/pal/l00_multiplayer_menu/func_L00_00710A60.c --diff
 */
#include "common.h"

typedef struct {
    u8 f00;
    s32 f04;
    s32 f08;
} Type1;
typedef struct {
    u8 pad00[0x118];
    Type1 f118[0];
} Type2;
typedef struct {
    s32 f00;
    s32 f04;
    u32 f08;
    u8 f0C;
} Type3;
typedef struct {
    u8 f00;
    s32 f04;
    u32 f08;
    s32 f0C;
    u32 f10;
} Type4;

extern Type3 D_004B7310[];
extern Type4 D_003F3F78[];
extern s32 func_L00_00710230(s32);
extern void func_L00_007102F0(s32 index, u32 *word, s32 value);

/* Record a request and propagate it to the indexed shared entry. */
s32 func_L00_00710A60(Type2 *context, s32 index, s32 mode, s32 value)
{
    s32 row = func_L00_00710230(index);
    s32 accepted = 1;
    Type2 *request = (Type2 *)((u8 *)context + row * sizeof(Type1));
    Type3 *config = D_004B7310 + row;
    request->f118[0].f00 = 1;
    request->f118[0].f04 = mode;
    request->f118[0].f08 = value;
    if (config->f0C != 0) {
        s32 slot = config->f04;
        if (D_003F3F78[slot].f00 != 0) {
            if (mode != 2 || D_003F3F78[slot].f0C != mode)
                accepted = 0;
        } else {
            D_003F3F78[slot].f00 = 1;
            D_003F3F78[slot].f0C = mode;
            D_003F3F78[slot].f08 = 0;
        }
        D_003F3F78[slot].f08 |= (D_004B7310 + index)->f08;
        func_L00_007102F0(index, &D_003F3F78[slot].f10, value);
    }
    return accepted;
}
