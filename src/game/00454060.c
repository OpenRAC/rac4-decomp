/* cflags: */
/* C from the PAL source src/pal/game/00454878.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    s16 x;
    s16 y;
} Size16;

typedef struct {
    u8 count0;
    u8 count1;
    u8 pad02[0x2E];
    u8 f30[0x10];
    u8 f40[0x10];
    Size16 f50[0x10];
    s32 f90[0x10];
    s32 fD0[0x10];
} Type1;

s32 D_0021ED5C = 0;
s32 D_0021ED60 = 0;
s32 D_0021ED64 = 0;
s32 D_0021ED68 = 0;
extern u32 D_002212CC;
extern s32 D_0021DE98;
extern u8 D_0021EE98;
extern s32 D_0021DF4C;
extern Type1 *D_0021DF20;
extern s32 D_003D7CC0[];
extern s32 D_003D7C00[];

extern int func_00449298(int a1, int a2);
extern s32 func_00449760(s32, s32, s32, s32);
extern void func_00454B68(s32);

/* Rebuild the per-slot handle tables when the frame counter changed or a refresh is pending. */
void func_00454060(void) {
    s32 i;
    s32 j;

    if (D_0021ED60 == D_002212CC && D_0021ED64 != 0 && D_0021ED68 != 0 && D_0021ED5C == 0) {
        return;
    }
    D_0021ED60 = D_002212CC;
    D_0021ED5C = 0;
    for (i = 0; i < 3; i++) {
        if (D_0021DE98 >= 0 && D_0021EE98 == 0 && i == 2) {
            continue;
        }
        for (j = 0; j < (&D_0021DF20)[i]->count0; j++) {
            Type1 *p = (&D_0021DF20)[i];
            D_003D7CC0[i * 16 + j] = func_00449298((s32)p + p->f90[j], p->f30[j]);
        }
        for (j = 0; j < (&D_0021DF20)[i]->count1; j++) {
            Type1 *p = (&D_0021DF20)[i];
            D_003D7C00[i * 16 + j] = func_00449760((s32)p + p->fD0[j], p->f50[j].x - 1, p->f50[j].y - 1,
                                             p->f40[j] == 0x14 ? 2 : 0);
        }
    }
    func_00454B68(D_0021DF4C);
}
