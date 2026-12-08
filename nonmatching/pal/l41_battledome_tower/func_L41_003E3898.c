/* Not matching yet. BYTES 16/428 (14 words differ).
 * Differing instruction offsets include 0x8, 0x10, 0x1C, 0x38 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L41_003E3898 nonmatching/pal/l41_battledome_tower/func_L41_003E3898.c --diff
 */
#include "common.h"
#include "pal/global_00222894.h"
#include "pal/l01_0046DD08.h"
#include "pal/mask_state.h"

typedef struct {
    s32 option0[2];
    s32 option1[2];
    s32 option2[2];
    s32 option3[2];
} SlotTable;

typedef struct {
    u8 pad00[0x65C];
    SlotTable *slots;
} TableOwner;

typedef struct {
    u32 field00;
    s32 (*check)(u8 *);
} Descriptor;

typedef struct {
    u8 pad00[0xAC];
    u8 *state;
} Object;

extern TableOwner D_L41_0036D600;
Descriptor *D_L41_00220FF4 = 0;

s32 func_L41_003E3898(Object *object)
{
    TableOwner *owner = &D_L41_0036D600;
    u8 *state = object->state;
    s32 result = 1;
    s32 count;
    s32 i;
    s32 index;
    u8 *entry;

    if (owner->slots == 0)
        return 1;
    if (D_L41_00220FF4 != 0 || (D_L41_00220FF4 = func_0046D428(0x1C2F, 0, 8)) != 0) {
        if (D_L41_00220FF4->check != 0) {
            count = ((s8 *)D_0021E078)[0x36];
            if (count <= 0)
                count = 1;
            for (i = 0; i < count; i++) {
                index = -1;
                switch (*state) {
                case 0:
                    index = owner->slots->option0[i];
                    break;
                case 1:
                    index = owner->slots->option1[i];
                    break;
                case 2:
                    index = owner->slots->option2[i];
                    break;
                case 3:
                    index = owner->slots->option3[i];
                    break;
                }
                if (index != -1) {
                    entry = D_00222894 + ((u32)index << 8);
                    if (entry[0x20] != 0xFE) {
                        if (entry[0x20] != 0xFD) {
                            if (entry != 0) {
                                if (D_L41_00220FF4->check(entry) == 0) {
                                    result = 0;
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}

/* December 8 PAL follow-up.
 * BYTES 16/428 (14 words differ).
 * The conditional signed-count precheck reproduces the retained bytes. The table owner and
 * count occupy opposite saved registers, and object address addition is commuted. Prove the
 * two-slot bound for the option rows before reusing the callback view.
 */

/* Reproduce: python3 tools/check_func.py --version pal func_L41_003E3898 nonmatching/pal/l41_battledome_tower/func_L41_003E3898.c --diff */
