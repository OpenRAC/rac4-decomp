/* Not matching yet: SIZE ours 676 / disc 756. Allocation branches fold more constants and reuse more intermediate values.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_0045F700 nonmatching/game/func_0045F700.c --diff
 */
#include "common.h"

extern u32 D_0023AB00[];
extern s32 D_001723B8, D_00221E28, D_0021EF14, D_0021DE10;
extern u32 D_0021DD70, D_0021DD74;
extern void *func_0011A518(void *, s32, s32);

/* Partition the work area according to the current level and allocation mode. */
void func_0045F700(void)
{
    u32 *state = D_0023AB00;
    int level;
    u32 first, second, third, base;
    s32 range;

    func_0011A518(state, 0, 0xE4);
    state[0] = 0;
    state[1] = 0x100000;
    state[2] = (D_001723B8 ? 0x54E6D7 : 0x5566FF) & ~0xFFF;
    first = state[2];
    second = first + D_00221E28;
    third = second + D_00221E28;
    state[3] = first;
    state[4] = second;
    state[5] = third;
    if (D_0021EF14) {
        state[6] = D_0021EF14;
        state[7] = third + 0x100000;
    } else {
        state[6] = third + 0x100000;
        state[7] = state[6] + 0xC2500;
    }
    state[0xA8 / 4] = state[0x20 / 4] = state[7] + 0x2000;
    state[0xD0 / 4] = 0x1FFC000;
    state[0xCC / 4] = 0x1F38000;
    level = D_0021DE10;
    state[0xC8 / 4] = (level <= 0 || (u32)(level - 41) < 40 || level == 0x1A0A || level == 0x25EC)
                      ? 0x1E9A000 : 0x1F38000;
    level = D_0021DE10;
    state[0xC4 / 4] = state[0xC8 / 4] - 0x40000;
    state[0xAC / 4] = state[0xC0 / 4] = state[0xC4 / 4] - 0x4B000;
    range = (u32)(level - 41) < 15 || (u32)(level - 61) < 15;
    if (range || level <= 0) {
        base = (state[0xAC / 4] - 0x10000) & ~63;
        state[0xAC / 4] = state[0xBC / 4] = base;
        if (D_0021DE10 < 0) {
            *(u32 *)base = 0;
        }
    } else {
        state[0xBC / 4] = 0;
    }
    level = D_0021DE10;
    base = state[0xBC / 4];
    D_0021DD74 = base + 8;
    D_0021DD70 = base;
    range = (u32)(level - 41) < 15 || (u32)(level - 61) < 15;
    if (range || level == 0) {
        state[0xAC / 4] = state[0xB8 / 4] = (state[0xAC / 4] - 0x200000) & ~63;
    } else {
        state[0xB8 / 4] = 0;
    }
    level = D_0021DE10;
    if (!((u32)(level - 41) < 15 || (u32)(level - 61) < 15 || level == 0)) {
        base = (state[0xAC / 4] - 0x32000) & ~63;
        state[0xB0 / 4] = base;
        state[0xAC / 4] = state[0xB4 / 4] = (base - 0x32000) & ~63;
    } else {
        state[0xB0 / 4] = state[0xB4 / 4] = 0;
    }
    state[0xD4 / 4] = 0x7000000;
    state[0xD8 / 4] = 0x7100000;
    state[0xDC / 4] = 0x7180000;
    state[0xE0 / 4] = 0x7200000;
}
