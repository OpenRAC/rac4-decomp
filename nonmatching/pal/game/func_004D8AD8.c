/* Not matching yet: SIZE ours 380 / disc 384. The selected entry uses PAL-qualified state and text buffer. Tail setup differs. */
/* Reproduce with python tools/check_func.py --version pal func_004D8AD8 nonmatching/pal/game/func_004D8AD8.c --diff */
#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Type1;
typedef struct { s32 f0; char *f4; s32 f8; } Type3;

extern void func_00498618(void *, s32, s32);
extern void func_004A1170(void *arg0);
extern void func_004A1240(void *, s32);
extern void func_004A1440(void *, s32 *, s32);
extern void func_004D8C58(void);
extern void func_004D8DF8(void);
extern s32 func_004D8F70(void);
extern s32 func_00505B20(void);
extern s32 D_0031E898[];
extern Type3 D_0031FD38[];
extern Type3 D_0031FDBC[];
extern Type1 D_0031FF90[];
extern char D_00320030[];
extern u8 D_0021FCB8__pal;
s32 D_0021FCBC__pal = 0;
char D_00221BF8__pal[8] = { 0 };

// Sets up the current slot's list of 11 entries from the D_0031FF90 table, plus the selected one.
void func_004D8AD8(void) {
    char *ent;
    s32 i;
    Type1 *values;

    ent = (char *)D_0031E898 + func_00505B20() * 0x528;
    func_004D8C58();
    func_004D8DF8();
    D_0021FCBC__pal = func_004D8F70();
    func_004A1170(ent + 0x4BC);
    for (i = 0; i < 11; i++) {
        func_004A1440(ent + 0x4BC, (s32 *)&D_0031FD38[i], -1);
        D_0031FD38[i].f0 = D_0031FF90[i].f0;
        D_0031FD38[i].f8 = D_0031FF90[i].f8;
        func_00498618(&D_00320030[i * 15], D_0031FF90[i].f4, 0);
        D_0031FD38[i].f4 = &D_00320030[i * 15];
    }
    values = D_0031FF90;
    if (D_0021FCBC__pal < 11) {
        D_0021FCB8__pal = 1;
        func_004A1240(ent + 0x4BC, D_0021FCBC__pal);
    }
    func_004A1440(ent + 0x4BC, (s32 *)D_0031FDBC, -1);
    func_00498618(D_00221BF8__pal, values[D_0021FCBC__pal].f4, 0);
    D_0031FDBC[0].f4 = D_00221BF8__pal;
    *(s32 *)(ent + 4) &= ~1;
    D_0031FDBC[0].f0 = values[D_0021FCBC__pal].f0;
    D_0031FDBC[0].f8 = values[D_0021FCBC__pal].f8;
}
