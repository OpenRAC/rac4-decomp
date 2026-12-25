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

/* Action handler for the self-destruct fuse: after 45 frames starts the action that detonates,
   swelling the moby over the last 20. */
s32 func_L01_004C1828(M_1828 *moby, s32 event) {
    V_1828 *pvars = moby->pVar;
    switch (event) {
    case 0:
        pvars->unk4B4 = 45;
        break;
    case 2:
        break;
    case 1:
        if (func_L01_0055D148(&pvars->unk4B4)) {
            func_L01_005AC748(moby, 4, func_L01_004C1908, 0, 0, 0, 0.0f);
        }
        if (pvars->unk4B4 < 20) {
            f32 time_left = pvars->unk4B4;
            time_left = time_left / 20.0f;
            moby->unk70 = moby->unk24->unk24 * func_L01_005949D8(1.0f, 1.5f, 1.0f - time_left);
        }
        break;
    }
    return 1;
}
