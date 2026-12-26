#include "common.h"
#include "names/levels.h"
typedef struct TurretMoby { u8 pad0[0x30]; u8 f30; u8 pad31; u16 f32; u8 pad34[0xAC - 0x34]; struct TurretMoby *fAC; u8 pad2[0xB8 - 0xB0]; s32 fB8; u8 pad3[0xD0 - 0xBC]; struct TurretMoby *fD0[4]; u8 pad4[0x228 - 0xE0]; struct TurretMoby *f228; u8 pad5[0x254 - 0x22C]; s32 f254; u8 pad6[0x274 - 0x258]; struct TurretMoby *f274; } TurretMoby;
/* Sets the turret's owner and parent moby, and copies the turret's update distance bytes and
   words to its walker base and legs, or to its ground base. */
s32 turret_set_owner(TurretMoby *moby, s32 owner) {
    TurretMoby *vars = moby->fAC;
    s32 i;
    TurretMoby **leg;
    vars->f254 = owner;
    moby->fB8 = owner;
    if (vars->f228 != 0) {
        vars->f228->f30 = moby->f30;
        vars->f228->f32 = moby->f32;
        leg = vars->f228->fAC->fD0;
        for (i = 3; i >= 0; i--) {
            if (*leg != 0) (*leg)->f32 = moby->f32;
            leg++;
        }
    } else if (vars->f274 != 0) {
        vars->f274->f32 = moby->f32;
    }
    return 1;
}
