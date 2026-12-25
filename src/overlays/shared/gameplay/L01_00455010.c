#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x2F10];
    s32 f2F10;
} Type1;

typedef struct {
    u8 pad0[0x3C];
    u8 f3C;
    u8 pad3D[2];
    u8 f3F;
    s16 f40;
    u8 pad42[6];
    Type1 *f48;
    u8 pad4C[0x1C];
    s32 f68;
    s32 f6C;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
} Type3;

typedef struct {
    u8 pad0[0x18];
    s32 f18[3][4];
    s32 f48[3][4];
} Type4;

extern s32 control_layout[];
extern Type4 D_00171D38;
extern s32 camera_invert_pitch[][10];
extern s32 camera_invert_yaw[][10];

/* Record the value and flags, then clear both slots for an inactive mode. */
void func_L01_00455010(Type3 *obj, s32 mode, s32 value, s32 flags)
{
    Type2 *state = obj->fAC;

    state->f40 = value;
    state->f3F = flags;
    if (mode == 1 && state->f68 == 0) {
        camera_invert_yaw[control_layout[state->f48->f2F10]][state->f3C] = 0;
        D_00171D38.f48[control_layout[state->f48->f2F10]][state->f3C] = 0;
        return;
    }
    if (mode == 2 && state->f6C == 0) {
        camera_invert_pitch[control_layout[state->f48->f2F10]][state->f3C] = 0;
        D_00171D38.f18[control_layout[state->f48->f2F10]][state->f3C] = 0;
    }
}
