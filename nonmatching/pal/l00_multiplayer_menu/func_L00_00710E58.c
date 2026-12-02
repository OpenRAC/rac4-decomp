/* PAL SCES_532.85 near miss.
 * BYTES 6/328 (2 words differ). Initializing the stack word changes the two instructions at +0x38 and +0x3C.
 * All subsequent words and all 11 relocations agree.
 * Tests up to 70 enabled conditions against mixed menu option values. The standalone draft uses the verified
 * mixed-value layout and shared menu option declaration. The earlier byte-identical exploration left the
 * stack word uninitialized before a callee read. This retained version initializes it and uses the canonical
 * bit-word getter and setter.
 * Run python3 tools/check_func.py --version pal func_L00_00710E58
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00710E58.c --diff.
 */
#include "common.h"

#include "pal/menu_options.h"

typedef struct {
    u8 pad00[0x20];
    u16 f20[3];
    u8 pad26[2];
    s32 f28[11];
} MenuOptionMixedValues;

s32 func_L00_00710440(s32 index, const MenuOptionMixedValues *values);

extern s32 func_L00_0070C490(s32 index, s32 value);
extern s32 func_L00_0070C4D0(s32 index, s32 word_address, s32 value);

typedef struct {
    u8 enabled;
    u8 pad01[3];
    u32 operation;
    s32 operand;
} MenuOptionCondition;

typedef struct {
    u8 pad00[0x118];
    MenuOptionCondition conditions[70];
} MenuOptionConditions;


s32 func_L00_00710E58(const MenuOptionConditions *config, const MenuOptionMixedValues *values)
{
    s32 ok = 1;
    s32 i;
    s32 word = 0;

    for (i = 0; i < 70 && ok; i++) {
        const MenuOption *option = &D_L00_004B7310[i];
        const MenuOptionCondition *condition = &config->conditions[i];
        if (condition->enabled && ((const u8 *)option)[0xC] == 0) {
            s32 expected;
            s32 actual;
            func_L00_0070C4D0(i, (s32)&word, condition->operand);
            expected = func_L00_0070C490(i, word);
            actual = func_L00_00710440(i, values);
            switch (condition->operation) {
            case 0:
                ok = expected > actual;
                break;
            case 1:
                ok = expected >= actual;
                break;
            case 2:
                ok = actual == expected;
                break;
            case 3:
                ok = expected <= actual;
                break;
            case 4:
                ok = expected < actual;
                break;
            case 5:
                ok = actual != expected;
                break;
            }
        }
    }
    return ok;
}
