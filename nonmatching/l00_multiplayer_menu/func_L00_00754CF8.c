/*
 * SIZE ours 172 / disc 168. The result store and conditional paths are scheduled differently.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00754CF8 nonmatching/l00_multiplayer_menu/func_L00_00754CF8.c --diff
 */
#include "common.h"

typedef struct Menu Menu;
typedef struct {
    u8 pad[0x140];
    void (*f140)(Menu *);
} MenuCallbacks;
struct Menu {
    u8 pad[0x58];
    MenuCallbacks *f58;
};
extern s32 D_00171948[];
extern s32 D_002215CC;
extern u32 D_0021DE80;
extern s32 func_L00_005D6FC8(void);
extern s32 func_0047F568(s32, s32, s32, s32, u8 *);

/* Updates menu state after checking the active mode and dialog status. */
void func_L00_00754CF8(Menu *menu) {
    s32 result;
    s32 *state = D_00171948;
    if (state[2] != 2) {
        result = 3;
    } else if (state[4] != 0 || func_L00_005D6FC8() == 0x12) {
        result = 1;
    } else {
        if (func_L00_005D6FC8() == 1) {
            func_0047F568(16, 1, 3, 0, NULL);
            D_0021DE80 = 6;
            menu->f58->f140(menu);
        }
        result = 3;
    }
    D_002215CC = result;
}
