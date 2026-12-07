#include "common.h"

typedef struct {
    s32 x0;
    u8 pad4[0x10 - 0x4];
    s8 name[0xD4 - 0x10];
    f32 xD4;
    u8 padD8[0xEC - 0xD8];
} Type1;

typedef struct {
    f32 x0;
    f32 x4;
} Type2;

extern Type1 D_0032FC98[];
extern Type2 D_003ADF18[];
extern f32 D_003ADF00[];

extern s32 func_00505B20(void);
extern s32 func_00505AD8(s32 a);
extern const char *func_0045E850(s32 id);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_00497810(u32 index);
extern s32 func_L00_0069D318(s32 handle, u32 value);
extern s32 func_L00_0069C530(s32 handle, float *a, float *b);
extern s32 func_L00_006A0070(s32 handle, f32 a, f32 b);
extern s32 func_L00_0069D4F0(u32 id, f32 amount);

/* Under context index, format the entry's name from the id string, flag it, set its scale from the table,
   then place handles 0xE0004..0xE0006 at the name's position and give them full amount; restore the context. */
void func_L01_005EAA08(s32 index, s32 id, s32 arg) {
    f32 x;
    f32 y;
    s32 saved = func_00505B20();

    func_00505AD8(index);
    func_0011D920(D_0032FC98[index].name, (s8 *)func_0045E850(id), arg);
    D_0032FC98[index].x0 |= 2;
    D_0032FC98[index].xD4 = D_003ADF18[func_00497810(index)].x4;
    x = 0.0f;
    y = 0.0f;
    func_L00_0069D318(0xE0004, 0);
    func_L00_0069D318(0xE0004, (u32)D_0032FC98[index].name);
    func_L00_0069C530(0xE0004, &x, &y);
    func_L00_006A0070(0xE0004, D_003ADF00[func_00497810(index)], y);
    func_L00_006A0070(0xE0005, x + 0.045f, y + 0.03f);
    func_L00_006A0070(0xE0006, x + 0.045f, y + 0.03f);
    func_L00_0069D4F0(0xE0004, 1.0f);
    func_L00_0069D4F0(0xE0005, 1.0f);
    func_L00_0069D4F0(0xE0006, 1.0f);
    func_00505AD8(saved);
}
