#include "common.h"
#include "names/game.h"
extern void func_L01_004B6BA8(void *);
extern void func_L01_005ABD28(void *, f32, f32);
extern void moby_start_action(void *, s32, void *, s32, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern void func_L01_004B8E10(void);
typedef struct S { u8 pad[0x50]; s32 f50; } S;
typedef struct O { u8 pad[0xAC]; S *p; } O;
/* For command 0 or 1, applies two per-second values from the parameters as per-frame values,
   starts action 7 and sets state 1; command 1 first sets bits 0xC00 of the pvar word at 0x50. */
void func_L01_004B90D8(O *moby, s32 command, f32 *params) {
    S *pvars = moby->p;
    func_L01_004B6BA8(moby);
    switch (command) {
    case 1:
        pvars->f50 |= 0xC00;
        func_L01_005ABD28(moby, params[0] * 0.016666668f, params[1] * 0.016666668f);
        moby_start_action(moby, 7, func_L01_004B8E10, 0, 0, 0, 4.5f);
        moby_set_state(moby, 1, 1);
        break;
    case 0:
        func_L01_005ABD28(moby, params[0] * 0.016666668f, params[1] * 0.016666668f);
        moby_start_action(moby, 7, func_L01_004B8E10, 0, 0, 0, 4.5f);
        moby_set_state(moby, 1, 1);
        break;
    }
}
