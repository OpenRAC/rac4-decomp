#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    vu0_q rows[4];
} Limb;

typedef struct {
    u8 *f00;
    u8 pad004[0x10 - 0x04];
    s32 f10;
    u8 pad014[0x50 - 0x14];
    u8 f50[0x14];
    f32 f64;
    u8 pad068[0x8C - 0x68];
    u8 f8C;
    u8 pad08D[0x170 - 0x8D];
    void *vehicle;
    u8 pad174[0x1CD - 0x174];
    u8 f1CD;
    u8 pad1CE[0x20F - 0x1CE];
    u8 f20F;
    u8 f210;
    u8 pad211;
    u8 f212;
    u8 pad213[0x220 - 0x213];
    Limb f220[2];
    Limb f2A0[5];
    Limb f3E0[3];
    Limb f4A0[3];
    Limb f560[3];
} Vars;

typedef struct {
    u8 pad00[0x24];
    f32 scale;
} MobyClass;

typedef struct Moby {
    u8 pad00[0x24];
    MobyClass *f24;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 pad31;
    s16 f32;
    u16 flags;
    u8 pad36[0x67 - 0x36];
    u8 f67;
    u8 pad68[0x70 - 0x68];
    f32 scale;
    u8 pad74[0xBE - 0x74];
    u8 fBE;
    u8 padBF;
    vu0_q basis[3];
    f32 angle[4];
} Moby;

extern void moby_delete(void *);
extern void func_0046C718(Moby *, s32, Limb *);
extern void moby_set_state(void *, s32, s32);
extern void func_L00_006A96C0(Moby *, s32);
extern void *func_L01_006ACC90(s32, Moby *);
extern void func_L01_006ACE20(void *, f32, f32, f32);
extern void func_L02_004C9030(Moby *);
typedef struct {
    s32 value;
} Setting;
extern Setting D_0021E6F4;
extern s32 D_0021E6F8;
extern s8 *match_rules;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}



/* Sets a hoverbike up: size, pose, vehicle record, health values and the joints of its model.
   Returns 0 and deletes it when it does not belong in this mode. */
s32 hoverbike_setup(Moby *moby, Vars *vars) {
    s32 i;

    if (vars->f212 && (D_0021E6F4.value != 0 || D_0021E6F8 != 1)) {
        moby_delete(moby);
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32 = 0x1FF;
    moby->scale = moby->f24->scale * 1.2f;
    moby->flags |= 0x100;
    euler_basis(moby, moby->angle);
    vars->f00 = vars->f50;
    moby->flags |= 0x5020;
    if (D_0021E6F4.value != 1) {
        vars->f10 = 0;
    }
    vars->f8C = 3;
    vars->f64 = 0.5f;
    moby->fBE &= 0xE7;
    func_L00_006A96C0(moby, -1);
    vars->vehicle = func_L01_006ACC90(0x2054, moby);
    if (D_0021E6F4.value == 1) {
        func_L01_006ACE20(vars->vehicle, 75.0f, 7.0f, 0.0f);
    } else {
        func_L01_006ACE20(vars->vehicle, 100.0f, 2.0f, 0.0f);
    }
    vars->f1CD = 0x40;
    func_0046C718(moby, 4, &vars->f2A0[0]);
    func_0046C718(moby, 7, &vars->f2A0[1]);
    func_0046C718(moby, 5, &vars->f2A0[2]);
    func_0046C718(moby, 8, &vars->f2A0[3]);
    func_0046C718(moby, 6, &vars->f2A0[4]);
    func_0046C718(moby, 2, &vars->f220[0]);
    func_0046C718(moby, 3, &vars->f220[1]);
    for (i = 0; i < 3; i++) {
        func_0046C718(moby, i + 10, &vars->f3E0[i]);
        func_0046C718(moby, i + 13, &vars->f4A0[i]);
        func_0046C718(moby, i + 16, &vars->f560[i]);
    }
    func_L02_004C9030(moby);
    if (D_0021E6F4.value == 1 && vars->f20F && match_rules[2] == 0) {
        vars->f20F = 0;
    }
    if (!vars->f20F) {
        moby->f67 = 8;
    }
    if (vars->f210) {
        moby_set_state(moby, 1, -1);
    }
    return 1;
}
