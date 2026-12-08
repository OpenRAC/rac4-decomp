/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_00506000 declared with an s64 second parameter.
 * src/pal/game/00506000.c defines it (s32 handle, s32 enabled); retail's sltiu/daddu copy only comes
 * from the s32 -> s64 widening, and with the s32 prototype the best form is BYTES 4/1152 (1 word differs).
 * Reproduce: python3 tools/check_func.py --version pal func_004B1120 nonmatching/pal/game/func_004B1120.c --diff
 */
#include "common.h"

typedef struct {
    s32 row;
    u8 active;
    u8 unknown5[3];
    s32 score;
} Record;

typedef struct {
    s32 f0;
    s32 f4;
    char text[0x1C];
    s32 f24[3];
    s32 count;
} Line;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10[3];
} Items;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Pair;

typedef struct {
    u8 unknown0[0xC];
    s32 fC;
} Totals;

typedef struct {
    u8 unknown0[0xA];
    u8 fA;
} Mode;

extern Line D_003096D0[];
extern Totals D_003096B0[];
extern Items D_003D1B38[];
extern Pair D_003D1B70[];
extern s32 D_L00_002228A8;
extern char D_0021F820__pal[];
extern Mode *D_0021E078;
extern void func_004B01F0(u8 **arg0, u8 **arg1);
extern u32 func_00499650(s32 row, s32 column);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern s32 func_00506760(u32 id, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_005063C0(s32 handle, u32 value);
extern s32 func_00506978(s32 handle, f32 a, f32 b);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_00506000(s32 handle, s64 enabled);
extern s32 func_00506590(s32 handle, u32 value);

/* Colours the two players' score rows and fills their score texts and icons. */
void func_004B1120(void)
{
    Record *records[2];
    s32 i;
    s32 j;
    s32 count;
    s32 light;
    s32 dark;
    s32 mid;
    s64 enabled;
    s32 handle;
    s32 allowed;

    i = 0;
    func_004B01F0((u8 **)&records[0], (u8 **)&records[1]);
    light = func_00499650(records[0]->row, 0);
    dark = func_00499650(records[0]->row, 2);
    mid = func_00499650(records[0]->row, 1);
    count = D_003096D0[0].count;
    func_00506760(func_004A1A60(&D_L00_002228A8, D_003D1B38[0].f4), dark, light, light, mid);
    for (; i < count; i++) {
        func_00506760(func_004A1A60(&D_L00_002228A8, D_003D1B70[i].f8), mid, light, light, dark);
        func_005063C0(func_004A1A60(&D_L00_002228A8, D_003D1B70[i].f4), dark);
    }
    light = func_00499650(10, 0);
    dark = func_00499650(10, 2);
    mid = func_00499650(10, 1);
    count = D_003096B0[0].fC - D_003096D0[1].count;
    for (; i < count; i++) {
        func_00506760(func_004A1A60(&D_L00_002228A8, D_003D1B70[i].f8), mid, light, light, dark);
        func_005063C0(func_004A1A60(&D_L00_002228A8, D_003D1B70[i].f4), dark);
    }
    light = func_00499650(records[1]->row, 0);
    dark = func_00499650(records[1]->row, 2);
    mid = func_00499650(records[1]->row, 1);
    count = D_003096B0[0].fC;
    func_00506760(func_004A1A60(&D_L00_002228A8, D_003D1B38[1].f4), dark, light, light, mid);
    for (; i < count; i++) {
        func_00506760(func_004A1A60(&D_L00_002228A8, D_003D1B70[i].f8), mid, light, light, dark);
        func_005063C0(func_004A1A60(&D_L00_002228A8, D_003D1B70[i].f4), dark);
    }
    for (i = 0; i < 2; i++) {
        if (records[i]->score >= 1000) {
            func_00506978(func_004A1A60(&D_L00_002228A8, D_003D1B38[i].f8), 0.8f, 0.8f);
        }
        func_0011D920((s8 *)D_003096D0[i].text, (s8 *)D_0021F820__pal, records[i]->score);
        handle = func_004A1A60(&D_L00_002228A8, D_003D1B38[i].f0);
        enabled = 0;
        if (records[i]->active) {
            allowed = !D_0021E078->fA;
            enabled = allowed;
        }
        func_00506000(handle, enabled);
        for (j = 0; j < 3; j++) {
            if (D_003096D0[i].f24[j]) {
                func_00506590(func_004A1A60(&D_L00_002228A8, D_003D1B38[i].f10[j]), D_003096D0[i].f24[j]);
            } else {
                func_00506590(func_004A1A60(&D_L00_002228A8, D_003D1B38[i].f10[j]), 0x754B);
            }
        }
    }
}
