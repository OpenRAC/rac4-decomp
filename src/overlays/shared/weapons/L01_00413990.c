/* cflags: -G16 */
/* C from the PAL source src/pal/overlays/shared/weapons/L01_00414558.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct Type1 Type1;

typedef struct Type2 {
    u8 pad0[0x4C];
    s32 (*f4C)(Type1 *);
} Type2;

struct Type1 {
    u8 pad0[0x14];
    Type2 *f14;
    u8 pad18[0x266D - 0x18];
    u8 f266D;
};

f32 D_L01_00220FC0[4] = {0.03f, 0.03f, 0.03f, 0.03f};
f32 D_L01_00220FD0[4] = {0.4f, 0.4f, 0.4f, 0.4f};
f32 D_L01_00220FE0[4] = {0.0f, 0.0f, 0.0f, 0.0f};
f32 D_L01_00220FF0[4] = {0.0261799395f, 0.0261799395f, 0.0261799395f, 0.0261799395f};
extern f32 D_L01_00222880[4];
extern f32 D_L01_00222890[4];
extern f32 D_L01_002228A0[4];
extern f32 D_L01_002228B0[4];
extern s32 D_L01_0021EC14;
extern void func_0043A118(s32, s32, s32, f32, f32, f32, f32);
extern void func_004E2C88(s32);

// If obj is set and its byte 0x266D is nonzero, gets idx from method 0x4C of obj->f14 and copies entry idx of D_L01_00220FC0/80/90/A0 into D_L01_00222890/50/60/30; if arg1 is set, also calls func_0043A118(idx, 0, 3, ...), sets D_L01_0021EC14 to 0xE0 and calls func_004E2C88(1).
void func_L01_00413990(Type1 *obj, s32 arg1)
{
    s32 idx;

    if (obj == 0 || obj->f266D == 0) {
        return;
    }
    idx = obj->f14->f4C(obj);
    D_L01_00222890[idx] = D_L01_00220FC0[idx];
    D_L01_002228A0[idx] = D_L01_00220FD0[idx];
    D_L01_002228B0[idx] = D_L01_00220FE0[idx];
    D_L01_00222880[idx] = D_L01_00220FF0[idx];
    if (arg1 != 0) {
        func_0043A118(idx, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        D_L01_0021EC14 = 0xE0;
        func_004E2C88(1);
    }
}
