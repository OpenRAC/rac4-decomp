/* Not matching yet: BYTES 16/712 (tools/try_func.py func_004777C8 --diff). Not part of the build. */
#include "vu0.h"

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
extern s32 func_00472560(s32 a0);
extern s32 func_00472590(s32 a0, s32 a1);
extern f32 func_004725D8(f32 a0, f32 a1);
extern void func_00491CC0(u128 *, u128 *, s32, s32, f32, s32, s32, f32, s32, s32);
extern s32 func_004E1F90(s32 arg0, s32 arg1, void *arg2);
extern Tbl D_003D0DC0[];
extern Tbl D_003D0DD8[];
extern Desc D_003D84B0[];

/* Emit three sparks at the position, two flashes and a sound at the object, and an optional area effect. */
void func_004777C8(u8 *arg0, u128 arg1, s32 arg2, f32 arg3, f32 arg4) {
    Tbl a;
    Tbl b;
    u128 vec[2];
    s32 i;

    vec[0] = arg1;
    qzero_f4(&vec[1]);
    for (i = 2; i >= 0; i--) {
        f32 speed = func_004725D8(8.0f, 10.0f) * (1.0f / 60.0f);
        a = D_003D0DC0[0];
        b = D_003D0DD8[0];
        func_00491CC0(&vec[0], &vec[1], a.v[func_00472560(6)], b.v[func_00472560(6)], arg3 * 400000.0f,
                      func_00472590(0xF, 0x14), func_00472590(0x19, 0x1E), speed * arg3, 0, 0);
    }
    if (arg0 != NULL) {
        func_00414128(arg0, &vec[0], &vec[1], arg3 * 4.0f, 0x14, 0x7F, 0x40, 0, 0x30);
        func_00414128(arg0, &vec[0], &vec[1], arg3 * 3.0f, 0x1D, 0x60, 0x20, 0, 0x20);
        if (arg0[0x20] != 0xFE) {
            if (arg0[0x20] != 0xFD && arg2 != -1) {
                func_004E1F90(arg2, 0, arg0);
            }
        }
    }
    if (arg4 != 0.0f) {
        if (arg4 > 0.0f) {
            D_003D84B0[0].f24 = arg4;
            D_003D84B0[0].f28 = arg4;
            D_003D84B0[0].f20 = arg4;
        } else {
            D_003D84B0[0].f24 = 13.0f;
            D_003D84B0[0].f28 = 13.0f;
            D_003D84B0[0].f20 = 13.0f;
        }
        func_004149F0((const char *)D_003D84B0, &vec[0], 0, 0);
    }
}
