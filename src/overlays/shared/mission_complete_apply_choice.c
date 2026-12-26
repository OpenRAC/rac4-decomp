/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_15.h"
#include "names/levels.h"

extern void func_L00_005C83A0(void);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void save_reset_keep_records(void);
s32 mission_complete_object = 0;
extern s32 is_multiplayer[];
extern s32 local_play_mode[];
extern s32 D_0021E6BC[];
extern s32 mission_complete_active[];
extern s32 D_222500[];

/* Resets the shared state globals, or hands the stored object to the state helper. */
void mission_complete_apply_choice(s32 arg0) {
    s32 v;

    if (arg0 != 0) {
        save_reset_keep_records();
        moby_set_state_level((u8 *)mission_complete_object, 7, -1);
    } else {
        v = 1;
        if (is_multiplayer[0] == 0) {
            if ((local_play_mode[0] ^ 1) == 0) {
                v = 0x15;
            }
        }
        D_222500[0] = v;
        D_0021E6BC[0] = 1;
        mission_complete_active[0] = 0;
    }
    func_L00_005C83A0();
}
