/* Not matching yet: BYTES 25/200 (11 words differ) (tools/try_func.py func_L01_003CD200 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x54];
    s32 f54;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *fAC;
} Type2;

typedef struct {
    s32 *f0;
    u8 pad4[0x2C];
} Type3;

typedef struct {
    u8 pad0[0x40];
    Type3 f40[1];
} Type4;

typedef struct {
    vu0_q f0[8];
} Type5;

Type2 *D_00220B70 = 0;
vu0_q *D_00220BA8 = 0;
extern vu0_q *D_00222B10;
extern Type4 *D_00222C18;
extern Type5 *D_00222DA0;
extern s32 D_00390250[];
extern void func_0044DAB0(void *, s32);

/* Places the four corners of a door's frame at the box that belongs to it. */
void func_L01_003CD200(s32 door) {
    Type3 *row = (Type3 *)(D_00220B70->fAC->f54 * sizeof(Type3) + (u32)D_00222C18 + 0x40);
    Type5 *box = &D_00222DA0[row->f0[D_00390250[door]]];
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222B10[i] = vu0_turn_point(D_00220BA8[i], box->f0, box->f0[3]);
    }
    func_0044DAB0(&D_00222B10, 1);
}
