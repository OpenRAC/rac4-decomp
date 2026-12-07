#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x320];
    s32 f320;
} Vars;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x28];
    f32 f48;
    u8 pad4C[0x60];
    Vars *fAC;
} Moby;

extern s32 D_00222E14;
extern s32 D_00222E60;
extern u16 *D_0028C0E0[];

extern s32 func_L00_005A81B0(u128 *, s32, Moby *, u128 *, f32);
extern void func_L01_004D4C58(Moby *m);
extern void func_004740D0(void *, s32, f32);
extern void func_00474368(void *, s32, s32);

/* Walks the u16 id list of slot arg0 in D_0028C0E0 (up to its end mark or a null object) and resets each
 * object: state 9 when func_L00_005A81B0 accepts it, otherwise func_L01_004D4C58 then state 3 or 1. */
void func_L01_004D4DB8(s32 arg0) {
    u16 *ent;
    Moby *m;
    Vars *v;

    if (arg0 == 0xFF) {
        return;
    }
    ent = D_0028C0E0[arg0];
    while ((arg0 & 0xFF) != 0xFF && arg0 <= D_00222E60 && ent != 0) {
        if ((s16)ent[-1] < 0 && ent != D_0028C0E0[arg0]) {
            break;
        }
        m = (Moby *)(D_00222E14 + ((*ent & 0x7FFF) << 8));
        if (m == NULL) {
            break;
        }
        v = m->fAC;
        if (func_L00_005A81B0(&m->f10, 1, NULL, NULL, 0.75f) == 0) {
            func_L01_004D4C58(m);
            if (v->f320 != 0) {
                func_00474368(m, 3, -1);
            } else {
                func_004740D0(m, 0, 0.0f);
                m->f48 = 1.0f;
                func_00474368(m, 1, -1);
            }
        } else {
            func_00474368(m, 9, -1);
        }
        ent++;
    }
}
