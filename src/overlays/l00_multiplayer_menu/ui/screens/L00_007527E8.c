#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_00751BA8(void *);
extern void mp_profile_editor_sync_fields(void *, s32);
extern s32 mp_profile_records[];
extern s32 D_00171950[];
s32 mp_edited_profile_index = 0;
s32 D_002213D4 = 0;

/* resets the menu state and advances the state machine */
void func_L00_007527E8(u8 *arg0) {
    s32 temp;

    arg0[0x281] = 0;
    temp = D_00171950[0];
    if (temp == 2) {
        D_002213D4 = temp;
        return;
    }
    func_L00_00751BA8((u8 *)mp_profile_records + mp_edited_profile_index * 0x1E0);
    mp_profile_editor_sync_fields(arg0, 0);
    D_002213D4 = 3;
}
