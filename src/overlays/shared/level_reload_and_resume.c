#include "common.h"
#include "names/levels.h"

extern void func_L00_00678EB8(void);
extern void func_L00_00675678(s32);
extern void func_L00_005C9DA0(void);
extern void moby_preview_reset(void);
extern void func_L00_0061DE50(void);
extern void level_asset_load_finish_pending(void);
extern void level_load_and_start(s32, s32);
extern void game_state_force_set(s32);
extern void moby_update_step_mp(void);
extern s32 D_00346968_[];
#define D_00346968 (D_00346968_[0])

// Run the initialization sequence and clear its flag.
void level_reload_and_resume(s32 arg0) {
    func_L00_00678EB8();
    func_L00_00675678(1);
    func_L00_005C9DA0();
    moby_preview_reset();
    func_L00_0061DE50();
    level_asset_load_finish_pending();
    level_load_and_start(0, arg0);
    game_state_force_set(0);
    moby_update_step_mp();
    D_00346968 = 0;
}
