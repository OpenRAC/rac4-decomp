/* Not matching yet. BYTES 42/156 (26 words differ).
 * Differing instruction offsets include 0x0, 0x4, 0x8, 0xC and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_00522410 nonmatching/pal/game/func_00522410.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad000[0x370];
    s32 currentDuration;
    u8 pad374[0x25CC - 0x374];
    s32 currentPrimaryAction;
    u8 pad25D0[4];
    s32 currentSecondaryAction;
    s32 previousPrimaryAction;
    s32 previousSecondaryAction;
    s32 previousDuration;
    s32 olderPrimaryAction;
    s32 olderSecondaryAction;
    s32 primaryActions[8];
    s32 secondaryActions[8];
    s32 durations[8];
    s32 count;
} PlayerActionHistory;

void func_00522410(PlayerActionHistory *history)
{
    s32 i;
    s32 count = history->count;
    s32 primary;
    s32 secondary;
    s32 duration;
    s32 previousPrimary;
    s32 previousSecondary;

    if (count >= 8)
        count = 7;
    for (i = count - 1; i >= 0; i--) {
        history->primaryActions[i + 1] = history->primaryActions[i];
        history->secondaryActions[i + 1] = history->secondaryActions[i];
        history->durations[i + 1] = history->durations[i];
    }

    count = (s32)((u32)history->count + 1);
    primary = history->currentPrimaryAction;
    secondary = history->currentSecondaryAction;
    duration = history->currentDuration;
    previousPrimary = history->previousPrimaryAction;
    previousSecondary = history->previousSecondaryAction;


    history->count = count < 9 ? count : 8;
    history->olderPrimaryAction = previousPrimary;
    history->olderSecondaryAction = previousSecondary;
    history->previousPrimaryAction = history->primaryActions[0] = primary;
    history->previousSecondaryAction = history->secondaryActions[0] = secondary;
    history->previousDuration = history->durations[0] = duration;
}
