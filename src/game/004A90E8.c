#include "common.h"

typedef struct {
    u8 pad0[0x8C];
    s32 f8C;
    u8 pad90[0x28];
} Type1;

typedef struct {
    u8 pad0[0x26E4];
    u8 *f26E4;
} Type2;

extern s32 func_004989F0(s32 kind);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern void func_004A8B10(s32 slot, s32 kind);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_00505B20(void);
extern void *func_00510BE8(s32 arg0);
extern s32 func_00547A98(s32 arg0);
extern s32 func_00548DA0(u8 *a0, s32 a1);
extern u8 func_0054A7E0(s32 base, s32 i);

extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 D_003D1760[];
extern s32 D_003D17A0[];
extern s32 D_221650;
extern Type1 D_308108[];

/* Updates up to 8 UI weapon-slot widgets based on availability and mode flags. */
void func_004A90E8(void) {
    s32 index = func_00505B20();
    Type1 *p = &D_308108[index];
    Type2 *obj = (Type2 *)func_00510BE8(index);
    s32 *row = &D_003D17A0[p->f8C * 8];
    s32 *col = D_003D1760;
    s32 i;

    for (i = 0; i < 8; i++) {
        if (row[i] != 0 && (u8)func_00548DA0(obj->f26E4, row[i]) != 0 &&
            !(D_0021EDD4 == 0 && D_0021EDD8 == 0 && func_00547A98(i) != 0)) {
            s32 val = func_0054A7E0((s32)obj->f26E4, row[i]);
            s32 h;
            func_00504F68(func_004A1A60(&D_221650, col[i] + 0x18), val > 0);
            h = func_004A1A60(&D_221650, col[i] + 0x18);
            func_00505328(h, func_004989F0(val));
            func_004A8B10(func_004A1A60(&D_221650, col[i] + 0xF), row[i]);
        } else {
            func_00504F68(func_004A1A60(&D_221650, col[i] + 0x18), 0);
            func_004A8B10(func_004A1A60(&D_221650, col[i] + 0xF), 0);
        }
    }
}
