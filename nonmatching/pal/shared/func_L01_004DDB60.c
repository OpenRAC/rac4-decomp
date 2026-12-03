/* cflags: -fno-schedule-insns2 */
/* SCES_532.85 near miss.
 * BYTES 3/116 (3 words differ). The pointer addition at +0x38 reverses its inputs.
 * The record byte is loaded and compared through a different register at +0x3C and +0x40.
 * Same result in all 13 PAL placements. All 39 references resolve with
 * the listed D_0038EAC0 bindings supplied to the audit. D_0021E8A4 uses
 * existing PAL bindings. D_0021E078 uses the same address in all placements.
 * D_0038EAC0 PAL placements:
 * 01:0038EAC0, 02:0038B640, 04:0038B5C0, 05:0038BA00, 06:0038B480
 * 07:0038B400, 08:0038B480, 10:0038B780, 11:0038B500, 13:0038B780
 * 14:0038B640, 15:0038B600, 41:0036D600
 * Reproduce:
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
