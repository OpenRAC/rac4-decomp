#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 f0; char *f4; s32 f8; } Entry;
typedef struct { s32 f0; s32 f4; s32 f8; } Row;
typedef struct { u8 pad0[0x528 - 0x4BC]; } List;
typedef struct { s32 f0; s32 f4; u8 pad8[0x4BC - 8]; List list; } Slot;

extern s32 text_format_signed_number(char *, s32, s32);
extern void func_004A1EA8(void *);
extern void func_004A1F78(void *, s32);
extern void func_004A2178(void *, s32, s32);
extern void func_004D8C58(void);
extern void func_004D8DF8(void);
extern s32 func_004D8058(void);
extern s32 func_00506BB8(void);
extern Slot D_0031E898[];
extern Entry D_0031FD38[];
extern Entry D_0031FDBC;
extern Row D_0031FF90[];
extern char D_00320030[][15];
u8 D_0021FCB8 = 0;
s32 D_0021FCBC = 0;
char D_00221BF8[8] = {0};

void func_004D8AD8(void)
{
    Slot *slot;
    s32 i;
    s32 ofs;

    slot = &D_0031E898[func_00506BB8()];
    func_004D8C58();
    func_004D8DF8();
    D_0021FCBC = func_004D8058();
    func_004A1EA8(&slot->list);
    for (i = 0; i < 11; i++) {
        func_004A2178(&slot->list, (s32)&D_0031FD38[i], -1);
        D_0031FD38[i].f0 = D_0031FF90[i].f0;
        D_0031FD38[i].f8 = D_0031FF90[i].f8;
        text_format_signed_number(D_00320030[i], D_0031FF90[i].f4, 0);
        D_0031FD38[i].f4 = D_00320030[i];
    }
    ofs = D_0021FCBC * 12;
    if (D_0021FCBC < 11) {
        D_0021FCB8 = 1;
        func_004A1F78(&slot->list, D_0021FCBC);
    }
    func_004A2178(&slot->list, (s32)&D_0031FDBC, -1);
    text_format_signed_number(D_00221BF8, D_0031FF90[D_0021FCBC].f4, 0);
    D_0031FDBC.f4 = D_00221BF8;
    slot->f4 &= ~1;
    D_0031FDBC.f0 = D_0031FF90[D_0021FCBC].f0;
    D_0031FDBC.f8 = D_0031FF90[D_0021FCBC].f8;
}
