#include "common.h"

typedef struct {
    u64 first;
    u64 second;
} Type1;

typedef struct {
    u32 f0;
    u16 f4;
    u16 f6;
} Type2;

typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad28[0x1C];
    s32 f44;
} Type3;

typedef struct {
    u8 pad0[0xC];
    Type3 *header;
    u8 pad10[8];
    Type2 *f18;
    Type2 *f1C;
} Type4;

extern u8 *D_00221E20;
extern u8 *D_002211FC;
extern s32 D_0021DA34, D_0021DA30, D_00221208;
extern s32 D_00221204;
u64 D_0021EB60 = 0, D_0021EB68 = 0;
s32 D_0021EB70 = 0;
extern Type1 D_00237D40[];
extern Type4 D_0023F430;
extern s32 D_001DFCF0[];
extern void func_00454338(void);

void func_00448C68(s32 mode)
{
    s32 i;
    s32 count;
    u8 *cursor = D_00221E20;
    s32 saved = D_0021DA34;

    D_002211FC = cursor;
    cursor += 16;
    count = D_00221208;
    D_00221E20 = cursor;
    D_0021DA30 = saved;
    D_00221204 = 0;

    if (count > 0) {
        Type1 *p = D_00237D40;
        s32 n = count;
        do {
            p++->first = 0;
        } while (--n != 0);
    }

    D_0021EB60 = 0;
    D_0021EB68 = 0;
    D_0021EB70 = 0;
    if (mode == 0) {
        for (i = 0; i < D_0023F430.header->f44; i++) {
            if (D_0023F430.f18[i].f4 >= D_001DFCF0[1] >> 8)
                D_0023F430.f18[i].f4 = 0;
        }
        {
            s32 j;
            for (j = 0; j < D_0023F430.header->f24; j++)
                D_0023F430.f1C[j].f4 = 0;
        }
    }
    func_00454338();
}
