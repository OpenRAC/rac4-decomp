/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL SCES_532.85 near draft.
 * BYTES 21/168 (12 words differ).
 * Canonical table D_00476F88 and the fallback sentinel recover their retail registers. The
 * flags mask and early initializations are reordered and the index and table base still
 * exchange registers. Confirm a compatible shared entry and callback contract. The prior draft
 * was a 164-byte size miss.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0053A918 nonmatching/pal/l00_multiplayer_menu/func_L00_0053A918.c --diff
 */
#include "common.h"

typedef void *(*PalMethodFactory)(void);

typedef struct {
    PalMethodFactory factory;
    s32 minimum;
    s32 maximum;
    u32 flags;
} PalMethodChoice;

extern s32 D_004A3054;
extern PalMethodChoice D_00476F88[];

PalMethodFactory func_L00_0053A918(s32 size, u32 flags)
{
    s32 bits;
    s32 index = 0;
    s32 fallback = -1;
    flags &= 2;
    bits = flags ? size : (s32)((u32)size << 6);
    if (D_004A3054 > 0) {
        do {
            if (D_00476F88[index].maximum >= bits) {
                if (bits < D_00476F88[index].minimum) {
                    break;
                }
                fallback = index;
                if ((D_00476F88[index].flags & 1) == 0) {
                    return D_00476F88[index].factory;
                }
            }
            ++index;
        } while (index < D_004A3054);
    }
    return fallback == -1 ? NULL : D_00476F88[fallback].factory;
}
