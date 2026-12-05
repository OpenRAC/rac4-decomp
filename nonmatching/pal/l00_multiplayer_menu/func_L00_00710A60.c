/* cflags: -fno-cse-follow-jumps -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 166/320 (54 words differ).
 * The option prefix has 70 words followed by the request records.
 * The indexed table addresses and both mapped calls agree.
 * Reproduce with python3 tools/check_func.py --version pal func_L00_00710A60 nonmatching/pal/l00_multiplayer_menu/func_L00_00710A60.c --diff
 */
#include "pal/menu_options.h"

typedef struct {
    u8 pending;
    u8 pad01[3];
    s32 mode;
    s32 value;
} MenuOptionRequest;
typedef struct {
    s32 optionValues[0x46];
    MenuOptionRequest requests[0x46];
} MenuOptionRequestContext;
typedef struct {
    u8 pending;
    u8 pad01[7];
    u32 mask;
    s32 mode;
    u32 packed;
} MenuOptionGroup;

extern MenuOptionGroup D_003F3F78[];
extern s32 func_L00_0070C410(s32);
extern s32 func_L00_0070C4D0(s32 index, s32 wordAddress, s32 value);

/* Record a request and propagate it to the indexed shared entry. */
s32 func_L00_00710A60(MenuOptionRequestContext *context, s32 index, s32 mode, s32 value)
{
    s32 row = func_L00_0070C410(index);
    s32 accepted = 1;
    MenuOptionRequest *request = &context->requests[row];
    MenuOption *config = D_L00_004B7310 + row;
    request->pending = 1;
    request->mode = mode;
    request->value = value;
    if (*(const u8 *)&config->f0C != 0) {
        s32 slot = config->kind;
        if (D_003F3F78[slot].pending != 0) {
            if (mode != 2 || D_003F3F78[slot].mode != mode)
                accepted = 0;
        } else {
            D_003F3F78[slot].pending = 1;
            D_003F3F78[slot].mode = mode;
            D_003F3F78[slot].mask = 0;
        }
        D_003F3F78[slot].mask |= (D_L00_004B7310 + index)->f08;
        func_L00_0070C4D0(index, (s32)&D_003F3F78[slot].packed, value);
    }
    return accepted;
}
