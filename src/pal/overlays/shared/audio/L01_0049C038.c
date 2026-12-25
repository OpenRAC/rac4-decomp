/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/tracked_moby.h"
#include "names/pal/level_01.h"

typedef struct G_0049A7E8 {
    u8 pad0[0x2E20];
    f32 unk2E20;
} G_0049A7E8;

PalTrackedMoby *announcer_moby = 0;
extern s32 D_0021DE3C;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern G_0049A7E8 *func_00511CC0(s32);
extern s32 func_L00_005A1078(void);
extern s32 func_00453CE8(void *);
extern s32 func_L01_0049C140(PalTrackedMoby *);
extern void func_L01_0049C210(PalTrackedMoby *);

/* Updates the active announcer moby: runs its two pause timers, plays a comment when allowed and
   records both players' health. */
void func_L01_0049C038(PalTrackedMoby *moby) {
    PalTrackedMobyVars *vars;
    PalTrackedMoby *active;
    u8 t;

    vars = moby->variables;
    if (func_L01_0049C140(moby) != 0) {
        return;
    }
    active = announcer_moby;
    if (active != moby) {
        return;
    }
    if ((u32)(D_0021DE3C - 1) < 2) {
        return;
    }
    if (func_L00_005A1078() != 0) {
        return;
    }
    t = active->unk20;
    if (t == 1 && func_00453CE8(&vars->unk20) != 0) {
        func_00453CE8(&vars->unk2C);
        if (D_0024AE20[0] != t && D_0024AE4C[0] <= 0) {
            if (vars->unk2C <= 0) {
                func_L01_0049C210(active);
            }
        } else if (vars->unk2C < 250) {
            vars->unk2C = 250;
        }
    }
    vars->unk18 = func_00511CC0(0)->unk2E20;
    vars->unk1C = func_00511CC0(1)->unk2E20;
}
