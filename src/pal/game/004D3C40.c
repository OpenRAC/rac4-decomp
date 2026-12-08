#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u32 unk14;
    u32 unk18;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Type2;

extern Type1 D_0031B6B0[];
extern Type2 D_003D2A00[];
extern s32 D_003D2A78[5][5];
extern s32 D_002219E0;

extern s32 func_00505B20(void);
extern void func_005026A8(s32 *slot, s32 arg1, s32 player);
extern s32 func_00505B70(s32 index, s32 handle);
extern s32 func_00497848(u32 i);
extern void func_005027A0(s32 *slot, s32 player, f32 time);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_005062D0(u32 id, const char *text);
extern const char *func_0045E850(s32 id);
extern s32 func_00505040(u32 id, s32 enabled);
extern s32 func_00507270(u32 id, s32 f4, s32 f20, s32 f8, s32 f10, s32 f40, s32 f80, s32 f100, u8 f200);
extern s32 func_00506408(u32 id, s32 a, s32 b, f32 value);

/* Builds menu 0x38: texts of elements 6-8, per row a label text and five enabled elements, row 4 label by unkC, element 5. */
void func_004D3C40(void)
{
    s32 i;
    s32 j;
    s32 player = func_00505B20();
    Type1 *e = &D_0031B6B0[player];
    Type2 *tbl;
    s32 *ids;
    s32 *texts;
    s32 *row;

    func_005026A8(&D_002219E0, 0x38, -1);
    func_00505B70(0x11, D_002219E0);
    func_005027A0(&D_002219E0, -1, func_00497848(player));
    func_005062D0(func_004A1A60(&D_002219E0, 6), 0);
    func_005062D0(func_004A1A60(&D_002219E0, 7), func_0045E850(0x177));
    func_005062D0(func_004A1A60(&D_002219E0, 8), func_0045E850(0x3782));
    tbl = D_003D2A00;
    texts = &tbl->f14;
    ids = &tbl->f4;
    for (i = 0; i < 5; i++) {
        row = D_003D2A78[i];
        func_005062D0(func_004A1A60(&D_002219E0, ids[i * 6]), func_0045E850(texts[i * 6]));
        for (j = 0; j < 5; j++) {
            func_00505040(func_004A1A60(&D_002219E0, *row++), 1);
        }
        if (i == 4) {
            if (e->unkC != 0) {
                func_005062D0(func_004A1A60(&D_002219E0, tbl[4].f4), func_0045E850(tbl[4].f14));
            } else {
                func_005062D0(func_004A1A60(&D_002219E0, tbl[4].f4), func_0045E850(0x16F));
            }
        }
    }
    func_00507270(func_004A1A60(&D_002219E0, 5), 1, 1, 1, 0, 0, 0, 0, 0);
    func_00505040(func_004A1A60(&D_002219E0, 5), 1);
    func_00506408(func_004A1A60(&D_002219E0, 5), 0xB4, 0xA, 0.00031f);
}
