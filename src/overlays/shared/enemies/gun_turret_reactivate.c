#include "common.h"
#include "names/levels.h"

typedef struct GunTurretReactivateVars {
    char _p0[0x194];
    s32 f194;
    char _p198[0x19C - 0x198];
    s32 f19C;
    char _p1A0[0x2A0 - 0x1A0];
    u32 sound_handle;
    char _p2A4[0x2C0 - 0x2A4];
    void *companion;
    char _p2C4[0x2C8 - 0x2C4];
    f32 f2C8;
} GunTurretReactivateVars;

typedef struct GunTurretReactivateMoby {
    char _p0[0x20];
    u8 f20;
    char _p21[0xAC - 0x21];
    GunTurretReactivateVars *vars;
    char _pB0[0xBC - 0xB0];
    s16 fBC;
    char _pBE[0xF8 - 0xBE];
    f32 fF8;
} GunTurretReactivateMoby;

extern void func_00591C70(GunTurretReactivateMoby *object, s32 arg1);
extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005E7538(void *, s32, f32);
extern void func_L00_005F1180(void *, void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void moby_unit_enable(u8 *obj);

/* Resets the object's state block and allocates its buffer on first use. */
void gun_turret_reactivate(GunTurretReactivateMoby *arg0) {
    GunTurretReactivateVars *p = arg0->vars;
    u8 *buf;

    p->f2C8 = arg0->fF8;
    func_L00_005E7538(arg0, 0, 0.0f);
    moby_unit_enable(arg0);
    p->f19C = 3;
    p->f194 = 0;
    if (p->companion == 0) {
        buf = func_L00_005DD000(0x2007, 0x80);
        p->companion = buf;
        if (buf != 0) {
            func_L00_005F1180(buf, arg0);
        }
    }
    p->sound_handle = 0xFFFFFFFF;
    moby_set_state_level(arg0, 1, -1);
    func_00591C70(arg0, 0);
}
