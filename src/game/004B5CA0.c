#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_0045E038(s32);
extern void *func_00510BE8(s32 arg0);
extern u8 D_0021EE18;
extern char D_0021F820[];
extern u8 *D_0021DDCC;

typedef struct {
    u8 pad[0x114];
    u8 f114[0x1F8 - 0x114];
} Rec;
extern Rec D_3098F0[];

typedef struct {
    u8 p[0xB4];
    u8 fB4[1];
} Type1;
extern Type1 D_00171D38[];

void func_004B5CA0(s32 arg0)
{
    Rec *rec = &D_3098F0[arg0];
    u8 *st;
    s32 idx;
    s32 label;
    s32 tag;
    char *fmt;
    s8 *text;

    if (D_0021EE18 != 0) {
        st = D_0021DDCC;
    } else {
        st = *(u8 **)((u8 *)func_00510BE8(arg0) + 0x2F00);
    }
    idx = st[0x54C] * 4 + st[0x558];
    fmt = D_0021F820;
    text = (s8 *)rec->f114;
    label = func_0045E038(0x3209);
    tag = func_0045E038(D_00171D38[0].fB4[idx] ? 0x175 : 0x176);
    func_0011D920(text, fmt, label, tag);
}
