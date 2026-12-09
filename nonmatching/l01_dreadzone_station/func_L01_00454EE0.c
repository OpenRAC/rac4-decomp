/* NTSC-U: SIZE ours 308 / disc 300.
 * The four settings accesses and state clearing are scheduled differently.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00454EE0 nonmatching/l01_dreadzone_station/func_L01_00454EE0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad0[0x2F10];
    s32 f2F10;
} Type1;

typedef struct {
    s32 f0;
    u8 pad4[0x38];
    u8 f3C;
    u8 pad3D[3];
    s16 f40;
    u8 pad42[2];
    s32 f44;
    Type1 *f48;
    u8 pad4C[0x1C];
    s32 f68;
    s32 f6C;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type3;

extern s32 D_001711D0[];
extern s32 D_00171E78[][10];
extern s32 D_00171E00[][10];
extern s32 D_00171D38[];
extern s32 func_00522868(s32, s32);
extern void func_L01_00456190(void);

/* Clears four settings for the object's slot and resets its state. */
void func_L01_00454EE0(Type3 *obj)
{
    Type2 *state = obj->fAC;

    D_00171E78[D_001711D0[state->f48->f2F10]][state->f3C] = 0;
    D_00171D38[D_001711D0[state->f48->f2F10] * 4 + state->f3C + 18] = 0;
    D_00171E00[D_001711D0[state->f48->f2F10]][state->f3C] = 0;
    D_00171D38[D_001711D0[state->f48->f2F10] * 4 + state->f3C + 6] = 0;
    if (state->f0 == 0) {
        func_00522868((s32)state->f48, 2);
    } else {
        func_00522868((s32)state->f48, 3);
    }
    state->f6C = 0;
    state->f40 = 0;
    state->f44 = 0;
    state->f68 = 0;
    func_L01_00456190();
}
