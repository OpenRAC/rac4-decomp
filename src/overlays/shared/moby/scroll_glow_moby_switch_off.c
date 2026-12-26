#include "common.h"
#include "names/levels.h"

/* Clear the state record's flag, re-init the object type, and zero the linked sub-record's field. */
extern void func_0054F548(void *o, u8 state, s32 type);

/* Clears the word at pvars+0x98, enters state 2 and, when pvars+0x90 is not negative, clears
   +0x18 of the record at pvars+0x94. */
void scroll_glow_moby_switch_off(void *moby) {
    void *vars;

    vars = *(void **)((u8 *)moby + 0xAC);
    *(s32 *)((u8 *)vars + 0x98) = 0;
    func_0054F548(moby, 2, -1);
    if (*(s32 *)((u8 *)vars + 0x90) >= 0) {
        *(s32 *)(*(u8 **)((u8 *)vars + 0x94) + 0x18) = 0;
    }
}
