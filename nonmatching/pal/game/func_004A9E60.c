/* PAL SCES_532.85 near miss. BYTES 18/428 (6 words differ).
 * Six instruction words differ in the two branch-likely sequences at +0x68 and +0x98.
 * Reproduce: python tools/check_func.py --version pal func_004A9E60 nonmatching/pal/game/func_004A9E60.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x8C];
    s32 f8C;
    u8 pad90[0xB8 - 0x90];
} InventoryMenuRoster;

typedef struct {
    u8 pad0[0x26E4];
    u8 *h;
} InventoryMenuHero;

extern s32 func_004989F0(s32 kind);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern void func_004A8B10(s32 slot, s32 kind);
extern s32 func_00504F68(u32, s32);
extern s32 func_00505328(s32, u32);
extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern s32 func_00547A98(s32 arg0);
extern s32 func_00548DA0(u8 *, s32);
extern s16 func_0054BD48(u8 *, s32);

extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern s32 D_003D17D0[];
extern s32 D_003D1810[][8];
extern s32 D_00221650;
extern InventoryMenuRoster D_00308108[];

void func_004A9E60(void) {
    s32 i = 0;
    s32 index = func_00505B20();
    InventoryMenuRoster *p = &D_00308108[index];
    InventoryMenuHero *obj = func_00510BE8(index);
    s32 *a = D_003D1810[p->f8C];
    s32 *b = D_003D17D0;

    do {
        if (*a == 0)
            goto hide;
        if (!(u8)func_00548DA0(obj->h, *a))
            goto hide;
        if (D_0021EE54 == 0 && D_0021EE58 == 0 && func_00547A98(i) != 0)
            goto hide;
        {
            s32 n = func_0054BD48(obj->h, *a);
            s32 h;
            func_00504F68(func_004A1A60(&D_00221650, *b + 0x18), n > 0);
            h = func_004A1A60(&D_00221650, *b + 0x18);
            func_00505328(h, func_004989F0(n));
            func_004A8B10(func_004A1A60(&D_00221650, *b + 0xF), *a);
            goto next;
        }
    hide:
        {
            func_00504F68(func_004A1A60(&D_00221650, *b + 0x18), 0);
            func_004A8B10(func_004A1A60(&D_00221650, *b + 0xF), 0);
        }
    next:
        i++;
        b++;
        a++;
    } while (i < 8);
}
