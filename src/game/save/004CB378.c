#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 current_level;
extern s32 level_change_pending;
extern s32 D_002212E0;
extern u8 D_00171D38[];
extern s32 memcard_screen_get_state(void);
extern s32 func_004CA8E8(void);
extern void func_00437CD8(s32);

s32 D_0021FA30 = 0;

/* Update the selected mode and synchronize its public byte. */
s32 func_004CB378(void)
{
    s32 initial;
    s32 mode_zero;
    s32 mode_nonzero;
    s32 current;
    s32 base;
    s32 result;
    s32 one;
    result = memcard_screen_get_state();
    if (result == 0x16) {
        result = 0;
        goto done;
    }
    one = 1;
    initial = current_level;
    level_change_pending = one;
    if (initial == 0x0F || initial == 0x23) {
        current_level = one;
    }
    result = func_004CA8E8();
    if (result != 0) {
        mode_nonzero = current_level;
        current_level = mode_nonzero % 0x14 + 0x14;
    } else {
        mode_zero = current_level;
        current_level = mode_zero % 0x14;
    }
    base = (s32)D_00171D38;
    current = current_level;
    D_002212E0 = current;
    if (D_0021FA30 != *(u8 *)(base + 0xBD)) {
        func_00437CD8(*(u8 *)(base + 0xBD));
        D_0021FA30 = *(u8 *)(base + 0xBD);
    }
    result = 0;
done:
    return result;
}
