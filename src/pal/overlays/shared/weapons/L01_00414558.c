/* cflags: -G16 */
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

f32 D_L01_00221070[4] = {0.03f, 0.03f, 0.03f, 0.03f};
f32 D_L01_00221080[4] = {0.4f, 0.4f, 0.4f, 0.4f};
f32 D_L01_00221090[4] = {0.0f, 0.0f, 0.0f, 0.0f};
f32 D_L01_002210A0[4] = {0.0261799395f, 0.0261799395f, 0.0261799395f, 0.0261799395f};
extern f32 D_L01_00222930[4];
extern f32 D_L01_00222940[4];
extern f32 D_L01_00222950[4];
extern f32 D_L01_00222960[4];
extern s32 D_L01_0021EC94;
extern void func_0043A710(s32, s32, s32, f32, f32, f32, f32);
extern void func_004E3BB0(s32);

// If obj is set and its byte 0x266D is nonzero, gets idx from method 0x4C of obj->f14 and copies entry idx of D_L01_00221070/80/90/A0 into D_L01_00222940/50/60/30; if arg1 is set, also calls func_0043A710(idx, 0, 3, ...), sets D_L01_0021EC94 to 0xE0 and calls func_004E3BB0(1).
void func_L01_00414558(Type1 *obj, s32 arg1)
{
    s32 idx;

    if (obj == 0 || obj->f266D == 0) {
        return;
    }
    idx = obj->f14->f4C(obj);
    D_L01_00222940[idx] = D_L01_00221070[idx];
    D_L01_00222950[idx] = D_L01_00221080[idx];
    D_L01_00222960[idx] = D_L01_00221090[idx];
    D_L01_00222930[idx] = D_L01_002210A0[idx];
    if (arg1 != 0) {
        func_0043A710(idx, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
        D_L01_0021EC94 = 0xE0;
        func_004E3BB0(1);
    }
}
