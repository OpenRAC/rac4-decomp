#include "common.h"
#include "names/game.h"

extern s32 func_004978C0(s32 i);
extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 func_00548DA0();

/* Fetch the record for the current owner, then call func_00548DA0 with its word at 0x26E4 and func_004978C0(arg0). */
void func_004C2F28(s32 arg0) {
    void *temp_s0;

    temp_s0 = local_hero_get(gui_context_current());
    func_00548DA0(*(s32 *)((u8 *)temp_s0 + 0x26E4), func_004978C0(arg0));
}
