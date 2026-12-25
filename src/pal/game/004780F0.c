#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef int u128 __attribute__((mode(TI)));
typedef u128 Quadword;

typedef struct {
    s32 v[6];
} Tbl;

typedef struct {
    u8 pad00[0x20];
    f32 f20;
    f32 f24;
    f32 f28;
} Desc;

extern void func_00414128(void *, u128 *, u128 *, f32, s32, s32, s32, s32, s32);
extern char *func_004149F0(const char *descriptor, const Quadword *position, u32 value, const Quadword *optional);
extern s32 func_00472E40(s32 a0);
extern s32 func_00472E70(s32 a0, s32 a1);
extern f32 func_00472EB8(f32 a0, f32 a1);
extern void func_004927B8(u128 *, u128 *, s32, s32, f32, s32, s32, f32, s32, s32);
extern s32 func_004E2EF0(s32 arg0, s32 arg1, void *arg2);
extern Tbl D_003D0E20[];
extern Tbl D_003D0E38[];
extern Desc D_003D8510[];

/* Emit three sparks at the position, two flashes and a sound at the object, and an optional area effect. */
void func_004780F0(u8 *arg0, u128 arg1, s32 arg2, f32 arg3, f32 arg4) {
    Tbl a;
    Tbl b;
    u128 vec[2];
    s32 i;

    vec[0] = arg1;
    qzero_r(&vec[1]);
    for (i = 2; i >= 0; i--) {
        f32 speed = func_00472EB8(8.0f, 10.0f) * 0.020000001f;
        a = D_003D0E20[0];
        b = D_003D0E38[0];
        func_004927B8(&vec[0], &vec[1], a.v[func_00472E40(6)], b.v[func_00472E40(6)], arg3 * 400000.0f,
                      func_00472E70(0xC, 0x11), func_00472E70(0x15, 0x19), speed * arg3, 0, 0);
    }
    if (arg0 != NULL) {
        func_00414128(arg0, &vec[0], &vec[1], arg3 * 4.0f, 0x11, 0x7F, 0x40, 0, 0x30);
        func_00414128(arg0, &vec[0], &vec[1], arg3 * 3.0f, 0x18, 0x60, 0x20, 0, 0x20);
        if (arg0[0x20] != 0xFE) {
            if (arg0[0x20] != 0xFD && arg2 != -1) {
                func_004E2EF0(arg2, 0, arg0);
            }
        }
    }
    if (arg4 != 0.0f) {
        if (arg4 > 0.0f) {
            D_003D8510[0].f24 = arg4;
            D_003D8510[0].f28 = arg4;
            D_003D8510[0].f20 = arg4;
        } else {
            D_003D8510[0].f24 = 13.0f;
            D_003D8510[0].f28 = 13.0f;
            D_003D8510[0].f20 = 13.0f;
        }
        func_004149F0((const char *)D_003D8510, &vec[0], 0, 0);
    }
}
