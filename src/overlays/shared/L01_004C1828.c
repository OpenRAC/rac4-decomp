/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division @divpad */
#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} C_1828;
typedef struct {
    u8 pad0[0x4B4];
    s32 unk4B4;
} V_1828;
typedef struct {
    u8 pad0[0x24];
    C_1828 *unk24;
    u8 pad28[0x48];
    f32 unk70;
    u8 pad74[0x38];
    V_1828 *pVar;
} M_1828;
extern s32 func_L01_0055D148(s32 *);
extern void func_L01_005AC748(M_1828 *, s32, void *, s32, s32, s32, f32);
extern f32 func_L01_005949D8(f32, f32, f32);
extern void func_L01_004C1908(void);

s32 func_L01_004C1828(M_1828 *m, s32 msg) {
    V_1828 *v = m->pVar;
    switch (msg) {
    case 0:
        v->unk4B4 = 45;
        break;
    case 2:
        break;
    case 1:
        if (func_L01_0055D148(&v->unk4B4)) {
            func_L01_005AC748(m, 4, func_L01_004C1908, 0, 0, 0, 0.0f);
        }
        if (v->unk4B4 < 20) {
            f32 t = v->unk4B4;
            t = t / 20.0f;
            m->unk70 = m->unk24->unk24 * func_L01_005949D8(1.0f, 1.5f, 1.0f - t);
        }
        break;
    }
    return 1;
}
