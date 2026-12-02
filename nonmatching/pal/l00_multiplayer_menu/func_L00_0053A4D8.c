/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 128 / disc 136. The compiler hoists the adjacent record address and uses a shorter copy loop.
 * Compare with tools/check_func.py --version pal func_L00_0053A4D8; use the retail span (136 bytes) if the catalogue joins entries.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0053A4D8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0053A4D8.c --diff. */
#include "common.h"

typedef void *(*PalMethodFactory)(void);

typedef struct {
    PalMethodFactory factory;
    s32 minimum;
    s32 maximum;
    u32 flags;
} PalMethodChoice;

extern s32 D_004A3054;
extern PalMethodChoice D_L00_00476F88[];

s32 func_L00_0053A4D8(s32 index)
{
    if (index < D_004A3054) {
        s32 cursor = index;
        s32 next = cursor + 1;
        for (; next < D_004A3054; ++next) {
            PalMethodChoice *entries = &D_L00_00476F88[cursor];
            cursor = next;
            entries[0] = entries[1];
        }
        --D_004A3054;
        return 0;
    }
    return 1;
}
