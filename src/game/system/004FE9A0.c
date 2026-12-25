#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct AssetLoad {
    char _p0[0x4];
    s32 level;
    s32 f8;
    char _pC[0x4];
    u8 f10;
    u8 f11;
    u8 f12;
    char _p13[0x6];
    u8 f19;
    u8 f1A;
    u8 f1B;
    char _p1C[0x4];
    s32 buffer;
    s32 state;
} AssetLoad;

typedef struct Type3 {
    s32 a;
    s32 b;
} Type3;

typedef struct Type2 {
    char _p0[0xCBB4];
    s32 f4BB4;
    char _p4BB8[0xC];
    s32 f4BC4;
    char _p4BC8[0xD010 - 0xCBC8];
    Type3 e[1];
} Type2;

extern AssetLoad level_asset_load[];
extern Type2 D_001C2040[];
extern s32 D_0023AB5C[];

extern s32 func_00157F98(void);
extern void func_001634A8(s32 repeat);
extern s32 func_00163840(s32, s32, s32, s32, s32, void (*)(), AssetLoad *);
extern s32 disc_read_is_busy(void);
extern s32 func_00469C40();
extern void func_004FECE8(AssetLoad *arg0, s32 arg1);
extern void func_004FED60();

/* Steps the state machine at `level_asset_load` once the disc is idle: reads the level's asset block,
   unpacks up to two compressed parts of it (the first to D_0023AB5C, the second to the given
   buffer) and then marks itself ready. */
void func_004FE9A0(void) {
    Type2 *base;
    s32 off;
    s32 b;

    func_00157F98();
    func_001634A8(0);
    if (disc_read_is_busy() != 0) {
        return;
    }
    switch (level_asset_load[0].state) {
    case 1:
        base = D_001C2040;
        if (base->e[level_asset_load[0].level].a != 0 && (b = base->e[level_asset_load[0].level].b) != 0) {
            off = level_asset_load[0].buffer + base->f4BC4 - (b << 11);
            func_001634A8(1);
            func_00163840(0, off, base->e[level_asset_load[0].level].a + base->f4BB4, base->e[level_asset_load[0].level].b, 0, func_004FECE8, level_asset_load);
        } else {
            func_004FECE8(level_asset_load, 0);
        }
        break;
    case 2:
        func_00163840(1, level_asset_load[0].level, 0, 0, 0, func_004FED60, level_asset_load);
        level_asset_load[0].state = 4;
        break;
    case 4: {
        Type2 *base4 = D_001C2040;
        s32 *hdr4 = (s32 *)(level_asset_load[0].buffer + base4->f4BC4 - (base4->e[level_asset_load[0].level].b << 11));
        if (hdr4[0] != 0) {
            func_00469C40((u8 *)hdr4 + hdr4[0] - (base4->e[level_asset_load[0].level].a << 11), D_0023AB5C[0]);
            level_asset_load[0].f19 = 1;
        } else {
            level_asset_load[0].f19 = 0;
        }
        level_asset_load[0].state = 5;
        break;
    }
    case 5: {
        Type2 *base5 = D_001C2040;
        s32 *hdr5 = (s32 *)(level_asset_load[0].buffer + base5->f4BC4 - (base5->e[level_asset_load[0].level].b << 11));
        if (hdr5[2] != 0) {
            func_00469C40((u8 *)hdr5 + hdr5[2] - (base5->e[level_asset_load[0].level].a << 11), level_asset_load[0].buffer);
            level_asset_load[0].f1A = 1;
        } else {
            level_asset_load[0].f1A = 0;
        }
        level_asset_load[0].state = 6;
        break;
    }
    case 6:
        if (level_asset_load[0].f1B != 0) {
            level_asset_load[0].state = 7;
        }
        break;
    case 7:
        if (level_asset_load[0].f8 != 0) {
            level_asset_load[0].f10 = 0;
        } else {
            level_asset_load[0].f10 = 1;
        }
        level_asset_load[0].f12 = 0;
        level_asset_load[0].state = 0;
        break;
    }
}
