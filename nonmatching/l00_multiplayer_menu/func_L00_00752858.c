/*
 * SIZE ours 124 / disc 120. The existing state global compiles as an absolute store, while retail uses a GP-relative store.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_00752858 nonmatching/l00_multiplayer_menu/func_L00_00752858.c --diff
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
extern s32 D_00171950[];
extern s32 D_002213D4;
extern u32 D_0021DE80;
extern void func_L00_0069DCD8(s32);
extern s32 func_0047F568(s32, s32, s32, s32, u8 *);

/* Opens the menu dialog when the current mode permits it. */
void func_L00_00752858(Menu *menu) {
    if (D_00171950[0] == 2) {
        func_L00_0069DCD8(10);
        func_0047F568(16, 1, 3, 0, NULL);
        D_0021DE80 = 7;
        menu->f58->f140(menu);
    }
    D_002213D4 = 2;
}
