/* cflags: -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss. BYTES 3/116 (3 words differ).
 * The pointer addition at +0x38 reverses its inputs. The record load
 * and compare at +0x3C and +0x40 use a different register. The score
 * holds in all 13 PAL placements.
 *
 * Three equivalent source variants emit identical function bytes with
 * these flags. Use index + D_0038EAC0 and a local byte before the mask
 * load, or compare mode == record[0x59E] after incrementing record by
 * index, or use the existing table layout and read f594[index + 10].
 * The layout is the one used by src/overlays/shared/L01_004CEE80.c.
 *
 * For the D_0038EAC0 HI16/LO16 pair at +0x30 and +0x34, use the
 * following PAL level bindings. The 12 shifted addresses and the level
 * 01 address resolve all 39 references when supplied to
 * PalChecker.data_places under (level_NN, D_0038EAC0).
 * D_0021E8A4 uses the existing PAL bindings and D_0021E078 has one
 * address across all copies.
 * 01 0038EAC0   02 0038B640   04 0038B5C0   05 0038BA00   06 0038B480
 * 07 0038B400   08 0038B480   10 0038B780   11 0038B500   13 0038B780
 * 14 0038B640   15 0038B600   41 0036D600
 *
 * Reproduce the byte comparison from the clone root with
 * python3 tools/check_func.py --version pal func_L01_004DDB60 nonmatching/pal/shared/func_L01_004DDB60.c --diff
 */
#include "common.h"
#include "pal/mask_state.h"

typedef struct {
    u8 pad00[5];
    u8 f5;
    u8 pad06[2];
    s32 index;
} State;

typedef struct {
    u8 pad00[0xAC];
    State *state;
} Object;

extern s32 D_0021E8A4;
extern u8 D_0038EAC0[];

s32 func_L01_004DDB60(Object *object)
{
    s32 mode = D_0021E8A4;
    State *state = object->state;
    s32 index;
    const u8 *record;

    if (mode != 1)
        return 1;
    index = state->index;
    if (index != 10)
        goto check_flag;
pass:
    return 1;
check_flag:
    if (!state->f5)
        return 1;

    record = D_0038EAC0 + index;
    state = D_0021E078;
    if (record[0x59E] == mode)
        goto pass;
    if (((const s8 *)state)[0x23])
        goto pass;
    if (((const s8 *)state)[0xA])
        goto pass;
    return 0;
}
