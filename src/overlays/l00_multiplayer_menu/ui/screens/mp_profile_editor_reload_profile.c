#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_00751B78(void *, s32, void *);
extern void mp_profile_record_init(void *);
extern void mp_profile_editor_sync_fields(void *, s32);
extern s32 mp_profile_records[];
extern s32 memcard_state[];
extern s32 D_002213D4;
s32 mp_profile_editor_new_profile = 0;
extern s32 mp_edited_profile_index;

/* advances the menu state when idle */
void mp_profile_editor_reload_profile(u8 *arg0) {
    D_002213D4 = 3;
    if (memcard_state[2] == 2 && memcard_state[0x75] == 0) {
        func_00751B78(arg0, 3, memcard_state);
        if (mp_profile_editor_new_profile != 0) {
            mp_profile_record_init((u8 *)mp_profile_records + mp_edited_profile_index * 0x1E0);
            mp_profile_editor_new_profile = 0;
        }
        mp_profile_editor_sync_fields(arg0, 0);
        arg0[0x280] = 1;
    }
}
