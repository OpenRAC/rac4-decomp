#include "common.h"
#include "names/game.h"

extern u8 D_00117A60[];
extern s32 D_00221408;
extern void func_004E7450(u8 *);
extern void func_004E7990(s32, u64, s32);
extern void func_00126E20(s32);
extern void moby_restore_scratch_table(void);
extern s32 func_00470BF0(s32, s32, s32, s32);
extern void moby_save_scratch_table(void);

/* Draws one moby or list of mobys: sets the GS state, restores the scratch table, builds the
   packets and saves the table again. */
void func_0046D2A0(s32 mobys, s32 count, s32 flags)
{
    func_004E7450(D_00117A60);
    func_004E7990(0x47, 0x5360B, 0);
    func_00126E20(0);
    moby_restore_scratch_table();
    D_00221408 = func_00470BF0(mobys, D_00221408, count, flags);
    moby_save_scratch_table();
    D_00221408 -= 0x10;
}
