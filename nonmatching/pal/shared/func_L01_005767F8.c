/* PAL SCES_532.85 near miss.
 * BYTES 9/84 (5 words differ). The callback and object use exchanged temporaries and the entry stores are
 * reordered. All 36 relocations match after applying the verified PAL bindings.
 * Improves the prior 24/84 L01 draft and the earlier 42/84 typed draft. The 32-entry queue, signed count and
 * callback signature follow the matched drain and reset helpers. The bindings below are evidence for the 12
 * PAL enqueue placements. Run the relocation audit with these per-level addresses.
 * Run python3 tools/check_func.py --version pal func_L01_005767F8
 * nonmatching/pal/shared/func_L01_005767F8.c --diff from the official clone.
 *
 * Level  D_00222380  D_00244F00
 * 01  00222D40  00267220
 * 02  002227C0  00263DA0
 * 04  00222740  00263D20
 * 05  00222B40  00264160
 * 06  002225C0  00263BE0
 * 07  002225C0  00263B60
 * 08  00222640  00263BE0
 * 10  002228C0  00263EE0
 * 11  002226C0  00263C60
 * 13  002228C0  00263EE0
 * 14  002227C0  00263DA0
 * 15  002226C0  00263D60
 */
#include "common.h"

typedef void (*DeferredCallback)(void *object, u8 mode);

typedef struct {
    DeferredCallback action;
    void *object;
    u8 mode;
} DeferredCallbackEntry;

extern s32 D_00222380;
extern DeferredCallbackEntry D_00244F00[32];

s32 func_L01_005767F8(DeferredCallback action, void *object, s32 mode)
{
    s32 count = D_00222380;
    DeferredCallbackEntry *entry;

    if (count >= 32)
        return 0;
    D_00222380 = count + 1;
    entry = &D_00244F00[count];
    entry->mode = mode;
    entry->action = action;
    entry->object = object;
    return 1;
}
