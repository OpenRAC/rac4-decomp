/* Not matched: PAL SCES_532.85.
 * BYTES 8/272 (3 words differ).
 * Before the func_004535C0 call retail loads lwc1 $f13, 0xC($s0) before the lui/addiu of &D_00222C28 in a0;
 * ours loads a0 first (same residue as func_L01_00483408).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_0046CAB8 nonmatching/pal/shared/func_L01_0046CAB8.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
} Type1;

typedef struct {
    Type1 f0[32];
    s32 f200;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type3;

typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0xA];
    s32 *f1C;
    u8 pad20[0x10];
} Type4;

typedef struct {
    u8 pad0[0x20];
    Type4 f20[1];
} Type5;

extern Type5 *D_00222D18;
extern s32 *D_00297780[];
extern s32 D_00222C28;
extern s32 func_004535C0(void *context, const f32 *position, f32 radius, f32 value);
extern void func_L01_0046CBC8(Type3 *obj, s32 *rec, u128 pos);

/* For each of the first 32 entries of the D_00222D18 list picked by the state's f200 (none when -1), when the entry is not negative and the matching state slot passes func_004535C0 with radius 256, calls func_L01_0046CBC8 with the D_00297780 record and the slot. */
void func_L01_0046CAB8(Type3 *arg0)
{
    Type2 *state = arg0->fAC;
    Type4 *list;
    s32 i;

    if (state->f200 == -1) {
        return;
    }
    list = &D_00222D18->f20[state->f200];
    for (i = 0; i < list->f10 && i < 32; i++) {
        if (list->f1C[i] >= 0) {
            if (func_004535C0(&D_00222C28, (f32 *)&state->f0[i], 256.0f, state->f0[i].fC) != -1) {
                func_L01_0046CBC8(arg0, D_00297780[list->f1C[i]], *(u128 *)&state->f0[i]);
            }
        }
    }
}
