#include "common.h"
#include "names/levels.h"
extern void func_L00_006A99F8(void *, void *);
extern s32 func_L00_006FF628(s32, s32);
extern void func_L00_007011A8(void *, s32, s32);
extern void weapon9_lob_moby_list_init(void);
extern void moby_set_state_level(void *, s32, s32);
/* Sets up the thrown weapon: finds its holder, clears its state fields, refreshes its upgrade
   stat, resets the arc and goes to state 1. */
void weapon9_lob_init(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    func_L00_006A99F8(moby, vars + 0x40);
    *(s32 *)(vars + 0x38) = -1;
    vars[0x4C] = 0;
    vars[0x4D] = 0;
    vars[0x4E] = 0;
    func_L00_007011A8(moby, 9, func_L00_006FF628(*(s32 *)(*(u8 **)(vars + 0x40) + 0x26E4), 9));
    weapon9_lob_moby_list_init();
    moby_set_state_level(moby, 1, -1);
}
