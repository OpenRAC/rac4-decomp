/* PAL near miss.
 * SIZE ours 404 / disc 384.
 * The imported state and text storage change address materialization and call scheduling.
 * The C owner and writable extent of D_00221BF8__pal remain unresolved.
 * The current D_0031FF90 and D_31FF90 views need reconciliation before integration.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_004D8AD8 nonmatching/pal/game/func_004D8AD8.c --diff
 */

#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Type1;
typedef struct { s32 f0; char *f4; s32 f8; } Type3;

extern s32 func_00498618(char *, s32, s32);
typedef struct {
    s32 f0, f4;
    u8 pad8[5];
    u8 fD;
    u8 padE[10];
} ClearRow;

typedef struct {
    u8 pad0[0x34];
    ClearRow *f34;
    u8 pad38[0x18];
    s32 f50, f54;
} ClearList;

typedef struct {
    u8 unknown0[12];
    u8 dirty;
    u8 unknownD[11];
} SelectionRow;

typedef struct {
    u8 unknown0[0x34];
    SelectionRow *rows;
    u8 unknown38[12];
    s32 (*validate)(s32);
    u8 unknown48[8];
    s32 count, selected;
    u32 flags;
} SelectionList;

extern void func_004A1170(ClearList *);
extern void func_004A1240(SelectionList *, s32);
extern void func_004A1440(void *, s32, s32);
extern void func_004D7D40(void);
extern void func_004D7EE0(void);
extern s32 func_004D8058(void);
extern s32 func_00505B20(void);
extern u8 D_0031E898[];
extern Type3 D_0031FD38[];
extern Type3 D_0031FDBC[];
extern Type1 D_0031FF90[];
extern char D_00320030[];
extern u8 D_0021FC10;
extern s32 D_0021FC14;
extern char D_00221BF8__pal[];

// Sets up the current slot's list of 11 entries from the D_0031FF90 table, plus the selected one.
void func_004D8AD8(void) {
    char *ent;
    s32 i;
    Type1 *values;

    ent = (char *)((u32)D_0031E898 + (u32)func_00505B20() * 0x528U);
    func_004D7D40();
    func_004D7EE0();
    D_0021FC14 = func_004D8058();
    func_004A1170((ClearList *)(ent + 0x4BC));
    for (i = 0; i < 11; i++) {
        func_004A1440(ent + 0x4BC, (s32)&D_0031FD38[i], -1);
        D_0031FD38[i].f0 = D_0031FF90[i].f0;
        D_0031FD38[i].f8 = D_0031FF90[i].f8;
        func_00498618(&D_00320030[i * 15], D_0031FF90[i].f4, 0);
        D_0031FD38[i].f4 = &D_00320030[i * 15];
    }
    values = D_0031FF90;
    if (D_0021FC14 < 11) {
        D_0021FC10 = 1;
        func_004A1240((SelectionList *)(ent + 0x4BC), D_0021FC14);
    }
    func_004A1440(ent + 0x4BC, (s32)D_0031FDBC, -1);
    func_00498618(D_00221BF8__pal, values[D_0021FC14].f4, 0);
    D_0031FDBC[0].f4 = D_00221BF8__pal;
    *(s32 *)(ent + 4) &= ~1;
    D_0031FDBC[0].f0 = values[D_0021FC14].f0;
    D_0031FDBC[0].f8 = values[D_0021FC14].f8;
}
