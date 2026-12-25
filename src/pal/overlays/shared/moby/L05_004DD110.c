#include "pal/object_data.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s64 func_L05_004DD4D0(u8 *);
extern void joint_layer_update(u8 *, u8 *, s32, f32, f32);
extern void moby_motion_update(void *);
extern s32 func_L01_00598028(void *, f32, f32, f32);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern s32 D_L05_00222284;

/* Advances the counter at +0x6A and runs the moby's per-frame joint, sound and attachment calls,
   unless func_L05_004DD4D0 is true or the state is 0xFD or 0xFE. */
void func_L05_004DD110(u8 *moby) {
    u8 *vars;
    u16 count;

    vars = (u8 *)((PalObject *)moby)->data;
    if (func_L05_004DD4D0(moby) != 0) {
        return;
    }
    if (moby == NULL || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        return;
    }
    count = *(u16 *)(moby + 0x6A);
    if (count <= 0xFFFE) {
        *(u16 *)(moby + 0x6A) = count + 1;
    }
    joint_layer_update(moby, vars + 0x4B0, 0, 0.0432f, 0.43200004f);
    moby_motion_update(moby);
    func_L01_00598028(moby, 40.0f, -1.0f, 0.0f);
    if (*(void **)(vars + 0x530) != NULL) {
        moby_attach_to_joint(moby, *(void **)(vars + 0x530), 1, D_L05_00222284);
    }
}
