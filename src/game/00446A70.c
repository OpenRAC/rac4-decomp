/* cflags: */
/* C from the PAL source src/pal/game/004470B0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
extern s32 D_002215D0;

typedef struct {
    char pad0[0x22];
    s16 f22;
    char pad24[0x4];
    s16 f28;
    char pad2A[0x2];
    s32 f2C;
    s32 f30;
    s32 f34;
    char pad38[0x340];
    s32 f378;
    s32 f37C;
} Type1;

typedef struct {
    char pad0[0x18];
    s32 f18;
    s32 f1C;
    char pad20[0x28];
    s32 f48;
} Type2;

typedef struct {
    Type2 f0[64];
    s32 f1300;
} Type3;

extern Type1 D_00235A40;
extern Type3 D_00235DD8;
extern s32 D_0021EBA8;
extern s32 func_004471A8(void);
extern s32 func_0048ADB0(void *manager, u32 id, f32 duration);

/* Steps to the next entry; its value is stored directly for kind 0, as base plus stride times (index - 1) for
 * kinds 1 and 2. The last entry starts a fade-out over 8.5; when no entry remains the state becomes 7. */
void func_00446A70(void) {
    s32 kind;

    if (func_004471A8() != 0) {
        kind = D_00235DD8.f0[D_00235A40.f22].f18;
        if (kind == 0) {
            D_00235A40.f2C = D_00235DD8.f0[D_00235A40.f22].f48;
        } else if (kind >= 0) {
            if (kind < 3) {
                D_00235A40.f2C = D_00235A40.f37C + D_00235A40.f378 * (D_00235DD8.f0[D_00235A40.f22].f1C - 1);
            }
        }
        D_00235A40.f30 = D_00235A40.f2C;
        if (D_00235A40.f22 >= D_00235DD8.f1300 - 1) {
            func_0048ADB0(&D_002215D0, D_0021EBA8, 8.5f);
        }
    } else {
        D_00235A40.f28 = 7;
    }
    D_00235A40.f34++;
}
