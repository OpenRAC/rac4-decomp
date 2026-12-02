/* Not matching yet. BYTES 14/176 (8 words differ).
 * Differing instruction offsets include 0x74, 0x78, 0x7C, 0x80 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_0075A808 nonmatching/pal/l00_multiplayer_menu/func_L00_0075A808.c --diff
 */
#include "common.h"

typedef struct Menu Menu;

typedef struct {
    u8 pad0[0x140];
    void (*callback140)(Menu *);
} MenuOps;

struct Menu {
    u8 pad0[0x58];
    const MenuOps *ops;
};

extern void func_0045CD78(void);
extern void func_L00_005C6768(s32 first, s32 second);
extern s32 func_0045E850(s32 stringId);
extern void func_L00_005C6810(s32 first, s32 second, s32 third, s8 flag);
extern void func_0047FEB0(s32 type, s32 first, s32 second, s32 third, s32 fourth);
extern s32 D_0021DF08;
s32 D_0022168C = 0;

void func_L00_0075A808(Menu *menu)
{
    s32 first;
    s32 second;
    s32 third;

    func_0045CD78();
    func_L00_005C6768(0x20, 0x10);
    first = func_0045E850(0x8E3);
    second = func_0045E850(0x8DF);
    third = func_0045E850(0x11E9);
    func_L00_005C6810(first, second, third, 0);
    func_0047FEB0(4, 1, 8, 0, 0);
    D_0021DF08 = 6;
    menu->ops->callback140(menu);
    D_0022168C = 5;
}
