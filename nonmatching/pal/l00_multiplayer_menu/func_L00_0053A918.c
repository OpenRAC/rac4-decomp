/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 164 / disc 168. The compiler changes the loop-entry scheduling and the fallback branch.
 * Compare with tools/check_func.py --version pal func_L00_0053A918; use the retail span (168 bytes) if the catalogue joins entries.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0053A918
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0053A918.c --diff. */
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

PalMethodFactory func_L00_0053A918(s32 size, u32 flags)
{
    s32 bits = (flags & 2) ? size : (s32)((u32)size << 6);
    s32 fallback = -1;
    s32 index = 0;
    if (D_004A3054 > 0) {
        do {
            PalMethodChoice *choice = &D_L00_00476F88[index];
            if (choice->maximum >= bits) {
                if (bits < choice->minimum) {
                    break;
                }
                fallback = index;
                if ((choice->flags & 1) == 0) {
                    return choice->factory;
                }
            }
            ++index;
        } while (index < D_004A3054);
    }
    return fallback == -1 ? NULL : D_L00_00476F88[fallback].factory;
}
