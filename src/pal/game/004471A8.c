#include "common.h"

typedef struct {
    char pad0[0x22];
    s16 f22;
    s16 f24;
} Type1;

typedef struct {
    s32 f0;
    char pad4[0x48];
} Type2;

typedef struct {
    char pad0[0x1C];
    Type2 f1C[63];
    char pad12D0[0x30];
    s32 f1300;
} Type3;

extern Type1 D_00235A40;
extern Type3 D_00235DD8;
extern s32 func_00447028(s32, s32 *, s32 *);

/* Steps to the next entry: an entry that yields a position continues there, otherwise advances the index and
 * reports whether it is still in range. */
s32 func_004471A8(void) {
    s32 out[2];

    if (D_00235A40.f22 == -1) {
        D_00235A40.f22 = 0;
        D_00235A40.f24 = 0;
        return 1;
    }
    if (func_00447028(D_00235DD8.f1C[D_00235A40.f22].f0, &out[0], &out[1]) != 0) {
        if (D_00235DD8.f1C[D_00235A40.f22].f0 != 0) {
            D_00235A40.f22 = out[0];
            D_00235A40.f24 = out[1];
            return 1;
        }
    }
    D_00235A40.f22++;
    D_00235A40.f24 = 0;
    return D_00235A40.f22 < D_00235DD8.f1300;
}
