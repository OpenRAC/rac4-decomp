/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/tracked_moby.h"

typedef struct G_0049A7E8 {
    u8 pad0[0x2E20];
    f32 unk2E20;
} G_0049A7E8;

PalTrackedMoby *D_00221D70 = 0;
extern s32 D_0021DE3C;
extern s32 D_0024AE20[];
extern s16 D_0024AE4C[];
extern G_0049A7E8 *func_00511CC0(s32);
extern s32 func_L00_005A1078(void);
extern s32 func_00453CE8(void *);
extern s32 func_L01_0049C140(PalTrackedMoby *);
extern void func_L01_0049C210(PalTrackedMoby *);

void func_L01_0049C038(PalTrackedMoby *arg0) {
    PalTrackedMobyVars *v;
    PalTrackedMoby *m;
    u8 t;

    v = arg0->variables;
    if (func_L01_0049C140(arg0) != 0) {
        return;
    }
    m = D_00221D70;
    if (m != arg0) {
        return;
    }
    if ((u32)(D_0021DE3C - 1) < 2) {
        return;
    }
    if (func_L00_005A1078() != 0) {
        return;
    }
    t = m->unk20;
    if (t == 1 && func_00453CE8(&v->unk20) != 0) {
        func_00453CE8(&v->unk2C);
        if (D_0024AE20[0] != t && D_0024AE4C[0] <= 0) {
            if (v->unk2C <= 0) {
                func_L01_0049C210(m);
            }
        } else if (v->unk2C < 250) {
            v->unk2C = 250;
        }
    }
    v->unk18 = func_00511CC0(0)->unk2E20;
    v->unk1C = func_00511CC0(1)->unk2E20;
}
