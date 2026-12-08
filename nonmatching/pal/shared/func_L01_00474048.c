/* Not matched: PAL SCES_532.85.
 * BYTES 8/436 (2 words differ).
 * The qzero(&vec[1]) store (sq $zero) is scheduled one slot before the addiu $a0, -1 for func_00472590;
 * retail has them the other way round (the qzero asm has no function unit, so it pairs with the lw).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00474048 nonmatching/pal/shared/func_L01_00474048.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[5];
    u8 f9;
} Type3;

typedef struct {
    u8 pad0[0x1A];
    u16 f1A;
} Type2;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xAC - 0x20];
    Type2 *fAC;
} Type1;

typedef struct {
    u8 pad0[0x170];
    u8 *f170;
} Type4;

extern Type4 D_00295998;
extern s32 func_00472590(s32 a0, s32 a1);
extern Type3 *func_00495C00(const vu0_q *position, const vu0_q *offset, s32 count, s32 flag0, u32 color0,
                            u32 color1, s32 flag1, f32 x, f32 y, f32 z);

/* Spawns one large burst at the object's position, then three smaller ones of shrinking size. */
void func_L01_00474048(Type1 *self) {
    vu0_q vec[2];
    Type2 *s1;
    Type3 *p;
    f32 x;
    f32 y;
    s32 i;

    qzero(&vec[1]);
    vec[0] = self->f10;
    s1 = self->fAC;
    p = func_00495C00(&vec[0], &vec[1], 0x32, func_00472590(-1, 1), 0xFF000000, 0, 0, 315000.0f, 525000.0f, 0.0f);
    if (p != NULL) {
        p->f9 = 0xF2;
        p->f2 = D_00295998.f170[2];
        p->f3 = 0x44;
        s1->f1A++;
    }
    x = 2.0f;
    y = 3.7f;
    for (i = 0; i < 3; i++) {
        Type3 *q = func_00495C00(&vec[0], &vec[1], 0xF, func_00472590(-2, 2), 0xFFBBBBBB, 0xBBBBBB, 0,
                          x * 210000.0f, y * 210000.0f, 0.0f);
        x -= 0.4f;
        y -= 0.4f;
        if (q != NULL) {
            q->f9 = 0xF2;
            q->f2 = D_00295998.f170[2];
            q->f3 = 0x44;
            s1->f1A++;
        }
    }
}
