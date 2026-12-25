#include "common.h"
#include "names/game.h"

extern s32 func_004978C0(s32);
extern void func_00497980(s32);
extern void func_004C2610(void);
extern void func_004C34D8(void);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32);
extern s32 alpha_mod_install(s32, s32, s32);
extern u8 D_30B7F8[];

// Check with `alpha_mod_install` for the current owner's entry. When it passes, run
// func_004C2610, func_00497980 (0x14) and func_004C34D8 and set bits 1, 4 and 5
// of its +8 flags; otherwise run func_00497980 (4).
void func_004C4018(void) {
    s32 result = 0;
    s32 index = gui_context_current();
    u8 *entry = D_30B7F8 + index * 0x74;
    void *object = local_hero_get(index);
    if (alpha_mod_install(*(s32 *)((u8 *)object + 0x26E4), func_004978C0(*(s32 *)(entry + 0xC)), *(s32 *)(entry + 0x18) + 1) != 0) {
        result = 1;
        func_004C2610();
    }
    if (result != 0) {
        func_00497980(0x14);
        func_004C34D8();
        *(s32 *)(entry + 8) |= 0x32;
    } else {
        func_00497980(4);
    }
}
